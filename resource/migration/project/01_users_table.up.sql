CREATE TABLE IF NOT EXISTS users (
    uid           INTEGER PRIMARY KEY,
    name          TEXT NOT NULL,
    contact       TEXT UNIQUE NOT NULL COLLATE NOCASE,
    email         TEXT UNIQUE NOT NULL COLLATE NOCASE,
    version       INTEGER NOT NULL DEFAULT 1,
    created_at    TEXT NOT NULL DEFAULT (DATETIME('now'))
);
