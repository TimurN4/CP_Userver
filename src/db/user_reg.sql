WITH new_user AS (
    INSERT INTO foodgram.users (user_name) VALUES ($1)
    RETURNING user_id
)
INSERT INTO foodgram.auth_credetials (email, password_hash, salt, user_id)
SELECT $2, $3, $4, user_id
FROM new_user
RETURNING user_id;