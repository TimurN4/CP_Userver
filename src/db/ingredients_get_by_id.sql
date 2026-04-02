SELECT name, is_organic, last_updated
FROM foodgram.ingredients
WHERE ingredient_id = $1;