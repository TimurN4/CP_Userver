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

Решением стал запуск самого бинарника с явным указанием аргументов: ./build-release/foodgram --config ./configs/static_config.yaml --config_vars ./configs/config_vars.yaml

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
