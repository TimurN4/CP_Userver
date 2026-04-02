DELETE FROM foodgram.subcriptions s
WHERE s.user_id = $1 AND s.author_id = $2;