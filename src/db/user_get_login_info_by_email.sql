SELECT user_id, salt, password_hash
FROM foodgram.auth_credetials
WHERE email = $1;