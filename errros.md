1) Сначала я не мог разобраться с тем как подключаются все заголовочные файлы, как их находит компилятор

Решение - я изучил CMakeLists, и стало понятно откуда он все берет
target_include_directories - за это отвечает

2) IntelliSense не видел заголовочные от userver, поээтому подсказок не было
Изначально я использовал clangd и пытался исправить devcontainer(Указал ему что compile_commands находятся в build-debug), но это не помогло

Решение: Я удалил clangd(Так как он конфликтовал с C++ расширением от MicroSoft) и снова скачал расширение C++ от MicroSoft
Далее я в панели я нажал cmake: configure и автоподсказки появились
К этому я пришел еще раз прочитав документацию по установке userver

Updated: оказывается cmake: configure генерировал compile_commands от которого зависит(пока не знаю как) будет ли intellisense показывать подсказки или нет

Я правильно заметил что только в main.cpp(и остальных исходниках которые я явно добавлял через append) были подсказки, а в src/models их не было
Это было потому что cmake не сгенерировал для src/compile_commands для них так как 
Я в cmake неправильно собирал библиотеку

Было
file(GLOB_RECURSE SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/*/[hc]pp)
Правильно
file(GLOB_RECURSE SOURCES 
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/**/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/**/*.hpp
)
После этого и появилось все в compile_commands


3) Я столкнулся с проблемой:
/home/user/service_template/src/main.cpp:31:18: note: in instantiation of function template specialization 'userver::components::ComponentList::Append<foodgram::handlers::user::get::Handler>' requested here
   31 |   component_list.Append<foodgram::handlers::user::get::Handler>();
      |                  ^
/home/user/service_template/src/handlers/users/users_get.hpp:8:7: note: candidate constructor (the implicit copy constructor) not viable: requires 1 argument, but 2 were provided
    8 | class Handler final : public Handler_base {
      |       ^~~~~~~
/home/user/service_template/src/handlers/users/users_get.hpp:8:7: note: candidate constructor (the implicit default constructor) not viable: requires 0 arguments, but 2 were provided
7 warnings and 1 error generated.

Прежде чем разбираться с этой проблемой нужно понимать следующее:

- Класс Б наследующийся от базового класса А просто содержит в себе поля А, которые можно инициализировать если в конструкторе Б написать : A(arg1, arg2, ...) или можно не писать
тогда поля будут заданы по умолчанию
- Когда мы в main.cpp пишем component_list.Append<foodgram::handlers::user::get::Handler>() userver создает экземпляр класса Handler передавая в него config и component_context
- Handler наследует Handler_base
Теперь к самой проблеме:
userver передает config, component_context в Handler но у Handler есть только конструктор по умолчанию который компилятор сам генерирует, поэтому тут можно использовать using Handler_base::Handler_base - который просто ГЕНЕРИРУЕТ все те же конструкторы которые есть у класса Handler_base, но только для класса Handler, а все остальные поля 
Handler инициализируются по умолчанию, поэтому pg_cluster_ надо инициализировать в Handler_base

4) Была проблема с запуском сервера: Я использовал шаблон сервиса, поэтому там были свои компоненты
Я их менял - удалил всякие gRPC из component_list, но сервис не запускался так как если ты регистрируешь компоненту в конфиге а потом ее не используешь то это critical error, и наоборот
если ты добавляешь в component_list компоненту и не обьявляешь ее то это тоже критическая ошибка
В общем настройки конфига очень чувствительны

5) make build-debug - просто билдит твой проект, а вот уже make start-debug/release уже не просто собирате твой бинарник а запускает python скрипт который билдит а потом 
создает временные конфиги которые находятся в файле build-release/Testing/Temporary/foodgram и берет из них все переменные для конфига
Он также создает тестовую базу чтобы там все прогнать 

Я не знал что конкретно делает start-release, поэтому думал что .Append<userver::components::TestsuiteSupport>() не нужна а без нее сервер не запускался так как искал ее и не находил
После подключения все заработало но у меня почему то подключался сервер к бд на порту 15384 и это было как раз из за того как работал start-release

Решением стал запуск самого бинарника с явным указанием аргументов: ./build-debug/foodgram --config ./configs/static_config.yaml --config_vars ./configs/config_vars.yaml

Также я забыл что мой сервис работает в dev container а сама моя бд тоже в работает в контейнере а два контейнера не видят друг друга
Поэтому я создал сеть myWeb и зарегал в ней и dev container и docker с бд теперь в конфиге я подключался не как к localhost а к dns имени postgres

6) Я делал запрос в бд который возвращал user_id, salt, password_hash и данный результат мапил на тип auth_data { sdt::string user_id, ...}
что было ошибкой так как тип SERIAL(который имеет первичный ключ) мапится на тип std::int32_t - это написано в документации 
Поэтому когда я залогинился я не заметил что Postman для ключа user_id вернул какие то непонятные данные

7) Я неправильно задавал срок годности токену, поэтому и декодирование выдавало исключение 
Я делал так 

std::string GenerateJWT(std::string id) {
    auto now = std::chrono::system_clock::now();
    auto exp_time = std::chrono::duration_cast<std::chrono::seconds>(now.time_since_epoch()).count() + (24 + 60 * 60);
    jwt::jwt_object token{jwt::params::algorithm("HS256"), jwt::params::secret("leetcode"), jwt::params::payload({{"id", id}, {"exp", std::to_string(exp_time)}})};
    return token.signature();
}

А нужно было так 

std::string GenerateJWT(std::string id) {
    auto now = std::chrono::system_clock::now();
    auto exp_time = std::chrono::duration_cast<std::chrono::seconds>(now.time_since_epoch()).count() + (24 + 60 * 60);
    jwt::jwt_object token{jwt::params::algorithm("HS256"), jwt::params::secret("leetcode")};
    token.add_claim("id", id);
    token.add_claim("exp", exp_time);
    return token.signature();
}

8) У меня был запрос 

SELECT * 
FROM foodgram.users AS u
JOIN foodgram.auth_credetials AS a ON u.user_id = a.user_id
WHERE u.user_id = $1;

В auth.cpp я делал

auto id = payload.get_claim_value<std::string>("id");
pg_cluster_->Execute(userver::storages::postgres::ClusterHostType::kSlave, sql::kUserGetFullInfoById, id);
request_context.SetData("id", std::optional<std::string>(id));

Из userver я передавал строку и получается в sql запросе первичный ключ сравнивался со строкой 


9) Перед тем как писать SQL запрос в src/db нужно бы проверять их в dbeaver так как я часто допускаю там ошибки и начинаю искать ошибку в самом хэндлере

10) В классе хэндлера не оказалось модификатора public, поэтому при компиляции была ошибка что не обнаружилось kName, поэтому пришлось явно указывать имя хэндлера в 
круглых скобках component_list.Append<foodgram::handlers::ingredients::get::all::Handler>("handler-ingredients-get-all");

11) У меня был хэндлер с URL = path: /api/v1/ingredients/{id} 
Я в postman посылал запрос по адресу : http://127.0.0.1:8080/api/v1/ingredients/?id=5 но запрос попадал на адрес http://127.0.0.1:8080/api/v1/ingredients
Нужно было посылать на адрес http://127.0.0.1:8080/api/v1/ingredients/5

12) Если запрос содержал COALESCE($1, field), то есть null может быть то чтобы его передать нужно сделать так
// GetPg().Execute(
//     userver::storages::postgres::ClusterHostType::kMaster,
//     sql::kTest,
//     std::optional<std::string>{} поэтому std::nullopt не подойдет 
// );

13) Я писал Parse для UserUpdateDTO в json которого некоторые ключи могли и не прийти поэтому всего его поля были optional
, в таком случае нужно писать  user.user_name = json["user_name"].As<std::optional<std::string>>(); а не просто .As<std::string>()

Userver по умолчанию не умеет преобразовывать json в обертки типо optional, для этого потребовалось подключить либу #include <userver/formats/parse/common_containers.hpp>

14) 

uto query_result = GetPg().Execute(
    userver::storages::postgres::ClusterHostType::kSlave,
    sql::kIngredientsGetById,
    std::stoi(request.GetPathArg("id"))
);

ans["ingredient"] = query_result.AsSingleRow<foodgram::dto::IngredientDTO>(userver::storages::postgres::kRowTag);

Вы абсолютно правы. В этом кусочке кода происходит «двойное превращение», за каждое из которых отвечает свой механизм:

Этап БД → C++ (Introspect):
Когда вызывается query_result.AsSingleRow<foodgram::dto::IngredientDTO>(userver::storages::postgres::kRowTag), драйвер Postgres берет строку из базы данных и с помощью вашего Introspect (через std::tie) раскладывает колонки по полям структуры в памяти C++.

kRowTag: Использование res.AsSingleRow<MyType>(pg::kRowTag) явно указывает драйверу, что вся строка целиком (row) должна быть интерпретирована как один объект указанного типа. Это часто применяется для:
Чтения всей строки в std::tuple.
Маппинга строки в пользовательскую структуру через механизм Composite

Introspect — это карта объекта
В этот момент драйвер заглядывает внутрь IngredientDTO. Он видит там метод Introspect, который возвращает std::tie(name, is_organic, ...).
Для драйвера это выглядит так:
«Ага, в этой структуре три поля. Значит, я возьму 1-ю колонку из результата запроса и положу в первое поле кортежа (name), 2-ю — во второе (is_organic) и так далее».


-- (Serialize) Этап C++ → JSON :
Когда вы пишете ans["ingredient"] = ..., библиотека видит, что вы пытаетесь положить сложный объект в JSON-словарь (ans). Она автоматически ищет функцию Serialize, которую вы объявили для этой структуры, и превращает C++ объект в JSON-формат.

-- (Parse) Когда мы пишем user = ans["user], то userver ищет перегрузку Parse и парсит json в struct

15) 

Такой запрос это просто кал, нельзя ставить в Where функцию которая изменяет бд, получилось так что для каждой строки выполнялась функция которая создавала новые записи
и все это длилось бесконечно заполняя таблицу одинаковыми записями

SELECT name
FROM foodgram.recipes
WHERE recipe_id = foodgram.recipe_creation(
	10011, 
	'Бодрый чай',
	'Сытная тема Можно хавать',
	ARRAY['Соль', 'Яйца', 'Картофель'],
	ARRAY[32, 33, 35]
);

16) 

CTE можно рассматривать как создание временной виртуальной таблицы которая существует в рамках одного запроса причем несколько cte могут идти подряд
Причем как можно заметить после них не ставится ; значит это все происходит в рамкках одного запроса поэтому
если не выполнится какой то их cte то не выполнится весь запрос и все откатится так как все что до ; это по сути один но сложный запрос а один запрос это транзакция

В CTE можно например использовать returning который работает после insert, update, delete

А можно просто сделать Select ... As smt, потом этот smt можно брать из этой smt 

Но важно знать что CTE работают с одним снимков данных, поэтому если CTE содержит DDL операции то внутри одного запроса это не видно

Так например я столкнулся с проллемой обновления рецепта

У меня была функция 
 CREATE OR REPLACE FUNCTION foodgram.recipe_update(
	author_id_input INT,
	recipe_id_input INT,
	ingredients_input TEXT[],
	amounts_input INT[],
	recipe_name_input TEXT DEFAULT NULL,
	recipe_description_input TEXT DEFAULT NULL
)
RETURNS INT
AS $$
	DECLARE
		count_of_existing_ingredients INT;
		true_recipe_author INT;
	BEGIN
		SELECT COUNT(*) INTO count_of_existing_ingredients
		FROM foodgram.ingredients AS i
		WHERE i.name = ANY(ingredients_input);

		IF count_of_existing_ingredients <> cardinality(ingredients_input) THEN
			RAISE EXCEPTION 'CANNOT CREATE RECIPE: ONLY % ingredients exists', count_of_existing_ingredients;
		END IF;
		
		SELECT r.author_id INTO true_recipe_author
		FROM foodgram.recipes r
		WHERE r.recipe_id = author_id_input;

		IF true_recipe_author IS NULL THEN
			RAISE EXCEPTION 'YOU DONT HAVE RECIPE WITH ID: %', recipe_id_input;
		END IF;
		
		WITH 
			delete_old_ingredients AS (
				DELETE FROM foodgram.ingredient_recipe
				WHERE recipe_id = recipe_id_input
			),
			update_recipe AS (
				UPDATE foodgram.recipes
				SET
					name = COALESCE(recipe_name_input, name),
					description = COALESCE(recipe_description_input, description)
				WHERE recipe_id = recipe_id_input
			)	
		INSERT INTO foodgram.ingredient_recipe (recipe_id, ingredient_id, amount)
		SELECT 
			recipe_id_input,
			i.ingredient_id,
			tmp.val_amount
		FROM unnest(ingredients_input, amounts_input) AS tmp(val_name, val_amount)
		JOIN foodgram.ingredients i ON i.name = tmp.val_name;
			
		RETURN 1;
	END;
$$
LANGUAGE plpgsql;

Если обновленный рецепт содержал абсолютно новые рецепты то проблем не было, но вот если в рецепте оставался хоть каккой то старый рецепт то мы с помощью первого with as
удаляли все старые(но наш запро с пока не видел этих изменений), а уже основной запрос вставлял все новые рецепты и получалось что в таблицу foodgram.ingredietn_recipe
вставлялась очередная пара (recipe_id, ingredient_id), что нарушало ограничение на уникальность 

Решением стало просто убрать with as так как функция работает и так в рамках одной транзакции


17) 

Такой запрос ничего не выводит так как это одна транзакция и она не видит свои изменения 

WITH new_recipe AS (
	SELECT foodgram.recipe_creation(
		10011, 
		'BOMBO CHA',
		'Smth nobody has ever seen',
		ARRAY['Тофу', 'Яйца', 'Перец болгарский'],
		ARRAY[32, 33, 35]
	) AS id
)
SELECT r.name, i.name  
FROM foodgram.recipes r
JOIN new_recipe nr ON r.recipe_id = nr.id 
JOIN foodgram.ingredient_recipe ir ON r.recipe_id = ir.recipe_id
JOIN foodgram.ingredients i ON ir.ingredient_id = i.ingredient_id;

18) 

Давай разложим всё по полочкам. В userver разделение на три файла — это стандарт индустрии, чтобы не править конфиги руками каждый раз, когда ты меняешь среду запуска.
Представь, что у тебя есть один бинарный файл (твой скомпилированный код), и ты хочешь запускать его в трёх разных ситуациях:

1. config_vars.yaml — Локальная разработка «на железе»
Это файл для запуска сервиса прямо в твоей ОС (Windows/Linux/Mac) без всяких Docker-контейнеров.
Как запускаешь: ./build/foodgram --config static_config.yaml --config-vars config_vars.yaml
Где база: Обычно это Postgres, установленный прямо на твой компьютер (доступен по localhost:5432).
Логи: Пишутся в консоль или в локальную папку проекта.
Зачем нужен: Это самый быстрый способ отладки. Тебе не нужно ждать сборки Docker-образа, ты просто нажал "Run" в IDE и через секунду сервис работает.
Твоя ситуация: В этом файле у тебя сейчас localhost, но так как ты работаешь в Dev Container, сервис не видит базу, которая в другом контейнере.

2. config_vars.docker.yaml — Работа в «стае» контейнеров
Этот файл нужен для запуска внутри Docker-сети (например, через docker-compose).
Как запускается: Когда ты делаешь docker-compose up, Docker запускает контейнер и передает ему именно этот файл.
Где база: Здесь адрес базы — это не localhost, а имя сервиса в Docker, например dbconnection: postgres:5432. Docker сам поймет, в какой контейнер отправить запрос.
Зачем нужен: Это максимально близкая к реальности среда («как на проде»). Ты проверяешь, как сервис общается с базой и другими микросервисами внутри сети.
Главная фишка: Этот конфиг упаковывается внутрь Docker-образа или монтируется в него.

-- P.S: Я все равно использовал обычный config_vars так как сам создал общую сеть для docker userver и docker postgresql


3. config_vars.testing.yaml — Лабораторные условия
Этот файл используется только инструментом testsuite (когда ты пишешь make test-debug или make start-debug).
Как запускается: Через Python-обертку pytest.
Где база: А вот тут магия. testsuite игнорирует твои записи о базе и подставляет свои (тот самый порт 15384).
Особенность: Здесь всегда включен флаг is-testing: true. Это открывает сервису «черный ход» (компонент tests-control), через который Python-тесты могут:
Узнать состояние кэшей.
Впрыснуть тестовые данные.
Остановить время.
Зачем нужен: Чтобы тесты были изолированными. Если ты запустишь тесты на «живой» базе из config_vars.docker, тесты могут удалить твои важные данные. А testing создает временную "песочницу", которая удаляется

Итоговое сравнение:
Файл	            Хост базы	            Режим тестирования	Кто «хозяин» запуска
config_vars	        localhost	            false	            Ты (ручной запуск бинарника)
config_vars.docker	postgres (имя в сети)	false	            Docker-compose
config_vars.testing	127.0.0.1:случайный_порt true	            pytest (testsuite)

Ты пытаешься использовать make start-debug (который предназначен для тестового окружения) для обычной разработки. Из-за этого:
Включается режим is-testing: true.
Python начинает подменять твои порты на свои (15384).
Твои настройки DNS (postgres:5432) затираются тестовыми

Этот файл используется только инструментом testsuite (когда ты пишешь make test-debug или make start-debug).
Как запускается: Через Python-обертку pytest.
Где база: А вот тут магия. testsuite игнорирует твои записи о базе и подставляет свои (тот самый порт 15384).
Особенность: Здесь всегда включен флаг is-testing: true. Это открывает сервису «черный ход» (компонент tests-control), через который Python-тесты могут:
Узнать состояние кэшей.
Впрыснуть тестовые данные.
Остановить время.
Зачем нужен: Чтобы тесты были изолированными. Если ты запустишь тесты на «живой» базе из config_vars.docker, тесты могут удалить твои важные данные. А testing создает временную "песочницу", которая удаляется после тестов.


В общем при start-debug используется config_vars_testing в котором is-testing: true и из за этого он берет и создают свои тестовую песочницу(бд) 
которая наполняется из файлов postgresql

Да, именно так. Testsuite в userver работает как автоматический администратор базы данных. Когда ты запускаешь тесты (или make start-debug), он сканирует указанную в conftest.py директорию и выстраивает базу с нуля. [1, 2] 
Вот как пошагово работает этот механизм:
1. Поиск схем (Discovery)
В твоем conftest.py есть вызов discover.find_schemas. Он идет в папку postgresql/schemas и ищет там .sql файлы. [1, 3] 

* Имя базы: В коде указано 'foodgram'. Это логическое имя, которое должно совпадать с названием в static_config.yaml.
* Файлы: Все SQL-скрипты из этой папки будут выполнены по порядку, чтобы создать таблицы, индексы и связи. [1, 4] 

2. Создание структуры
Фикстура pgsql_local_create делает следующее:

   1. Запуск Postgres: Если база еще не запущена, testsuite находит установленный Postgres в системе.
   2. Создание БД: Создает новую чистую базу данных специально для этого прогона.
   3. Применение схем: Выполняет все найденные SQL-файлы. После этого у тебя есть готовая пустая БД со всей нужной структурой. [5, 6] 

3. Наполнение данными (Fixtures)
Помимо схем, testsuite умеет наполнять базу данными перед каждым тестом: [6, 7] 

* Папка с данными: В твоем случае это postgresql/data (указана в фикстуре initial_data_path).
* Автозагрузка: Если в этой папке лежит файл с именем foodgram.sql, testsuite выполнит его автоматически перед началом тестов.
* Точечная загрузка: Ты можешь создавать SQL-файлы с именами тестов (например, test_hello.sql), и они будут применяться только для конкретного теста test_hello.py. [3] 

4. Очистка между тестами
Это самая крутая фишка. После каждого теста testsuite автоматически откатывает изменения или очищает таблицы, чтобы следующий тест начинался в идеально чистой среде. Именно поэтому он создает "временную" базу на случайном порту — чтобы не испортить твои реальные данные. [6, 8] 
Что это значит для тебя:
Если ты хочешь добавить новую таблицу, тебе не нужно создавать её вручную через консоль Postgres. Просто создай новый .sql файл в postgresql/schemas/, и при следующем запуске make start-debug она появится сама.
Если ты хочешь, чтобы я помог:

* Настроить автоматическое создание таблиц при запуске.
* Разобраться, почему схема не подхватывается (если есть ошибки).
* Показать пример, как написать данные для теста в .sql файл.
Дай знать!


В общем чтобы работало все норм при start-debug нужно настраивать conftest


19) 