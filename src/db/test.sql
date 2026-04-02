UPDATE foodgram.users 
SET 
	bio = COALESCE($1, bio)
WHERE user_id = 10011;