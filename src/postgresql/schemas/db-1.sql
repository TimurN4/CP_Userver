CREATE SCHEMA IF NOT EXISTS foodgram;

CREATE TABLE IF NOT EXISTS foodgram.users (
    user_id SERIAL PRIMARY KEY,
    user_name VARCHAR(255) NOT NULL,
    bio TEXT NOT NULL DEFAULT '<Hey there! I am using foodgram!>',
    last_updated TIMESTAMP DEFAULT NOW()
);

CREATE TABLE IF NOT EXISTS auth_credetials (
    email VARCHAR(255) PRIMARY KEY ,
    password_hash TEXT NOT NULL,
    salt VARCHAR(255) NOT NULL,
    user_id INT NOT NULL,
    last_updated timestamp DEFAULT NOW(),
    FOREIGN KEY(user_id) REFERENCES users(user_id) ON DELETE CASCADE
);