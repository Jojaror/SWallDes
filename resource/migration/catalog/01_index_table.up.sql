CREATE TABLE IF NOT EXISTS projects_index (
    id              INTEGER PRIMARY KEY AUTOINCREMENT,
    project_name    TEXT NOT NULL,
    file_path       TEXT NOT NULL UNIQUE,
    last_modified   TEXT NOT NULL DEFAULT (datetime('now'))
);
