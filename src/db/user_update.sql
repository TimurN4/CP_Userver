WITH updated_user AS (
    UPDATE foodgram.users
    SET
        user_name = COALESCE($2, user_name),
        bio = COALESCE($3, bio)
    WHERE user_id = $1
    RETURNING user_id
)
UPDATE foodgram.auth_credetials AS au
SET
    email = COALESCE($4, email),
    password_hash = COALESCE($5, password_hash),
    salt = COALESCE($6, salt)
FROM updated_user
WHERE au.user_id = updated_user.user_id;
