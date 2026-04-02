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

--DROP INDEX IF EXISTS foodgram.user_id_fk;
CREATE INDEX auth_cred_user_id_fk ON foodgram.auth_credetials(user_id);
CREATE INDEX sub_user_id_fk ON foodgram.subcriptions(user_id);
CREATE INDEX sub_author_id_fk ON foodgram.subcriptions(author_id);
CREATE INDEX recipes_author_id_fk ON foodgram.recipes(author_id);
CREATE INDEX ing_recipe_recipe_id_fk ON foodgram.ingredient_recipe(recipe_id);
CREATE INDEX ing_recipe_ingredient_id_fk ON foodgram.ingredient_recipe(ingredient_id);
-- ###############

-- DROP FUNCTION IF EXISTS foodgram.recipe_creation;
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

-- DROP FUNCTION foodgram.recipe_update;
-- update function 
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
				DELETE FROM foodgram.ingredient_recipe AS ir
				WHERE ir.recipe_id = recipe_id_input
			),
			update_recipe AS (
				UPDATE foodgram.recipes r
				SET
					name = COALESCE(recipe_name_input, r.name),
					description = COALESCE(recipe_description_input, r.description)
				WHERE r.recipe_id = recipe_id_input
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



