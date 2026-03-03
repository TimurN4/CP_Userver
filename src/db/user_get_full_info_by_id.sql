SELECT * 
FROM foodgram.users AS u
JOIN foodgram.auth_credetials AS a ON u.user_id = a.user_id
WHERE u.user_id = $1;