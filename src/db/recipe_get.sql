SELECT u.user_name, r.name, r.description, i.name, i.is_organic, ir.amount,  r.last_updated 
FROM foodgram.recipes r 
JOIN foodgram.ingredient_recipe ir ON r.recipe_id = ir.recipe_id
JOIN foodgram.ingredients i ON ir.ingredient_id = i.ingredient_id 
JOIN foodgram.users u ON u.user_id = r.author_id 
WHERE r.recipe_id = $1;