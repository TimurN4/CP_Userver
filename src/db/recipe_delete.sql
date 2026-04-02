DELETE FROM foodgram.recipes r
WHERE r.author_id = $1 AND r.recipe_id = $2
RETURNING r.recipe_id;