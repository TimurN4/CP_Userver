CREATE SCHEMA IF NOT EXISTS foodgram;

--DROP TABLE foodgram.auth_credetials;
--DROP TABLE foodgram.ingredient_recipe ;
--DROP TABLE foodgram.subcriptions ;
--DROP TABLE foodgram.ingredients ;
--DROP TABLE foodgram.favorite ;
--DROP TABLE foodgram.recipes ;
--DROP TABLE foodgram.users;

--DROP TABLE auth_credetials;
--DROP TABLE ingredients_recipes;
--DROP TABLE subscriptions ;
--DROP TABLE ingredients ;
--DROP TABLE favorite ;
--DROP TABLE recipes ;
--DROP TABLE users;

--TRUNCATE TABLE foodgram.favorite  CASCADE;
--TRUNCATE TABLE foodgram.auth_credetials CASCADE;
--TRUNCATE TABLE foodgram.users CASCADE;
--TRUNCATE TABLE foodgram.subcriptions CASCADE;
--TRUNCATE TABLE foodgram.ingredient_recipe CASCADE;
--TRUNCATE TABLE foodgram.recipes CASCADE;
--TRUNCATE TABLE foodgram.ingredients CASCADE;

CREATE TABLE IF NOT EXISTS foodgram.users (
    user_id SERIAL PRIMARY KEY,
    user_name VARCHAR(255) NOT NULL,
    bio TEXT NOT NULL DEFAULT '<Hey there! I am using foodgram!>',
    last_updated TIMESTAMP DEFAULT NOW()
);

CREATE TABLE IF NOT EXISTS foodgram.auth_credetials (
	user_id INT PRIMARY KEY,
    email VARCHAR(255) UNIQUE NOT NULL,
    password_hash TEXT NOT NULL,
    salt VARCHAR(255) NOT NULL,
    last_updated timestamp DEFAULT NOW(),
    FOREIGN KEY(user_id) REFERENCES foodgram.users(user_id) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS foodgram.subcriptions (
	user_id INT REFERENCES foodgram.users(user_id) ON DELETE CASCADE,
	author_id INT REFERENCES foodgram.users(user_id) ON DELETE CASCADE,
	last_updated timestamp DEFAULT NOW(),
	PRIMARY KEY(user_id, author_id),
	CHECK(user_id <> author_id)
);

CREATE TABLE IF NOT EXISTS foodgram.recipes(
	recipe_id SERIAL PRIMARY KEY,
	author_id INT REFERENCES foodgram.users(user_id) ON DELETE CASCADE,
	name VARCHAR(255) NOT NULL,
	description TEXT NOT NULL, 
	last_updated TIMESTAMP DEFAULT NOW()
);

CREATE TABLE IF NOT EXISTS foodgram.ingredients(
	ingredient_id SERIAL PRIMARY KEY,
	name VARCHAR(255) UNIQUE NOT NULL,
	is_organic BOOLEAN DEFAULT TRUE,
	last_updated TIMESTAMP DEFAULT NOW()
);

--ALSO CREATING INDEX ON (author_id, name)
--ALTER TABLE foodgram.recipes
--ADD CONSTRAINT unique_recipe_by_author UNIQUE(author_id, name);

CREATE TABLE IF NOT EXISTS foodgram.ingredient_recipe(
	recipe_id INT REFERENCES foodgram.recipes(recipe_id) ON DELETE CASCADE,
	ingredient_id INT REFERENCES foodgram.ingredients(ingredient_id) ON DELETE CASCADE,
	PRIMARY KEY(recipe_id, ingredient_id),
	amount DECIMAL(10, 5),
	last_updated TIMESTAMP DEFAULT NOW()
);

--CREATE TABLE IF NOT EXISTS foodgram.favorite(
--	user_id INT REFERENCES foodgram.users(user_id) ON DELETE CASCADE,
--	recipe_id INT REFERENCES foodgram.recipes(recipe_id) ON DELETE CASCADE,
--	PRIMARY KEY(user_id, recipe_id)
--);

--DROP INDEX IF EXISTS foodgram.user_id_fk;
CREATE INDEX auth_cred_user_id_fk ON foodgram.auth_credetials(user_id);
CREATE INDEX sub_user_id_fk ON foodgram.subcriptions(user_id);
CREATE INDEX sub_author_id_fk ON foodgram.subcriptions(author_id);
CREATE INDEX recipes_author_id_fk ON foodgram.recipes(author_id);
CREATE INDEX ing_recipe_recipe_id_fk ON foodgram.ingredient_recipe(recipe_id);
CREATE INDEX ing_recipe_ingredient_id_fk ON foodgram.ingredient_recipe(ingredient_id);
-- ###############

-- Найти всех на кого подписан пользователь
SELECT s.user_id, s.author_id, u.user_name, u.bio
FROM foodgram.subcriptions s
JOIN foodgram.users AS u ON s.author_id = u.user_id
WHERE s.user_id = 10001;

INSERT INTO foodgram.subcriptions (user_id, author_id) VALUES
(10001, 1),
(10001, 2),
(10001, 3),
(10001, 4);

DELETE FROM foodgram.subcriptions s
WHERE s.user_id = 10001 AND s.author_id = 4;


SELECT * FROM foodgram.users u 
JOIN foodgram.auth_credetials ac ON u.user_id = ac.user_id 
WHERE u.user_name = 'Tobender Magfiland';

SELECT * FROM foodgram.users u 
JOIN foodgram.auth_credetials ac ON u.user_id = ac.user_id 
WHERE u.user_id = 10011;


UPDATE foodgram.users 
SET 
	user_name = 'Raymondo'
WHERE user_id = 10011;

SELECT * FROM foodgram.users u 
JOIN foodgram.auth_credetials ac ON u.user_id = ac.user_id 
WHERE u.user_name  = 'archibaldo';

-- Удалить пользователя
DELETE FROM foodgram.users u
WHERE u.user_id = 10002;

-- Полная информация о пользователе
SELECT * FROM foodgram.users u 
JOIN foodgram.auth_credetials ac ON u.user_id = ac.user_id
LIMIT 15;

SELECT r.name, i."name"  FROM foodgram.recipes r
JOIN foodgram.ingredient_recipe ir ON r.recipe_id = ir.recipe_id
JOIN foodgram.ingredients i ON ir.ingredient_id = i.ingredient_id 
WHERE r.recipe_id = 1;


-- create recipe function
CREATE OR REPLACE FUNCTION foodgram.recipe_creation(
    author_id_input INT,
    recipe_name_input TEXT,
    description_input TEXT,
    ingredients_input TEXT[],
    amounts_input INT[]
)
RETURNS INT
AS $$
    DECLARE
        new_recipe_id INT;
        count_of_found INT;
    BEGIN
        SELECT COUNT(*) INTO count_of_found
        FROM foodgram.ingredients
        WHERE name = ANY(ingredients_input);

        IF count_of_found <> cardinality(ingredients_input) THEN
            RAISE EXCEPTION 'CANNOT CREATE RECIPE: ONLY % ingredients exists', count_of_found;
        END IF;
        
        INSERT INTO foodgram.recipes (author_id, name, description)
        VALUES (author_id_input, recipe_name_input, description_input)
        RETURNING recipe_id INTO new_recipe_id;

        INSERT INTO foodgram.ingredient_recipe (recipe_id, ingredient_id, amount)
        SELECT 
            new_recipe_id,
            i.ingredient_id,
            tmp.val_amount 
        FROM unnest(ingredients_input, amounts_input) AS tmp(val_name, val_amount)
        JOIN foodgram.ingredients i ON i.name = tmp.val_name;      
        
        RETURN new_recipe_id;
    END;
$$
LANGUAGE plpgsql;


-- update function 
CREATE OR REPLACE FUNCTION foodgram.recipe_update(
	author_id_input INT,
	recipe_id_input INT,
	recipe_name_input TEXT DEFAULT NULL,
	description_input TEXT DEFAULT NULL,
	ingredients_input TEXT[] DEFAULT NULL,
	amounts_input INT[] DEFAULT NULL,
	is_organic_input BOOLEAN[] DEFAULT NULL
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
			RAISE EXECEPTION 'CANNOT CREATE RECIPE: ONLY % ingredients exists', count_of_existing_ingredients;
		END IF;
		
		SELECT r.author_id INTO true_recipe_author
		FROM foodgram.recipes r
		WHERE r.recipe_id = author_id_input;

		IF true_recipe_author IS NULL THEN
			RAISE EXECEPTION 'YOU DONT HAVE RECIPE WITH ID: %', recipe_id_input;
		END IF;

		WITH 
			delete_old_ingredients AS (
				DELETE FROM foodgram.ingredient_recipe AS ir
				WHERE ir.recipe_id = recipe_id_input
			),
			update_recipe AS (
				UPDATE foodgram.recipe r
				SET
					r.name = COALESCE(recipe_name_input, r.name),
					r.description = COALESCE(recipe_description_input, r.description)
				WHERE r.recipe_id = recipe_id_input
			)	
			INSERT INTO foodgram.recipe_ingredient ir (recipe_id, ingredient_id, amount
			 foodgram.ingredient_recipe ir
			INSERT 
		RETURN 
	END;
$$
LANGUAGE plpgsql;

--DROP FUNCTION foodgram.recipe_creation;

SELECT r.recipe_id, u.user_name, r.name, r.description, i.name, i.is_organic, ir.amount,  r.last_updated 
FROM foodgram.recipes r 
JOIN foodgram.ingredient_recipe ir ON r.recipe_id = ir.recipe_id
JOIN foodgram.ingredients i ON ir.ingredient_id = i.ingredient_id 
JOIN foodgram.users u ON u.user_id = r.author_id 
WHERE r.author_id = 10011;


SELECT *
FROM foodgram.ingredients i;

SELECT foodgram.recipe_creation(
	10011, 
	'Бодрый чай',
	'Сытная тема Можно хавать',
	ARRAY['Соль', 'Яйца', 'Картофель'],
	ARRAY[32, 33, 35]
);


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
	
DELETE FROM foodgram.recipes 
WHERE author_id = 10011;

SELECT * FROM foodgram.ingredient_recipe ir 
WHERE ir.recipe_id = 33397;

SELECT * FROM foodgram.recipes r 
WHERE r.recipe_id = 33398 AND r.author_id = 1001;

DELETE FROM foodgram.recipes r
WHERE r.author_id = 1001 AND r.recipe_id = 33398;


