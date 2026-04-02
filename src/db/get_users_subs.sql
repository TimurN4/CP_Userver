SELECT s.author_id, u.user_name, u.bio
FROM foodgram.subcriptions s
JOIN foodgram.users AS u ON s.author_id = u.user_id
WHERE s.user_id = $1;