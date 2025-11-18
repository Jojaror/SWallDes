

CREATE TABLE IF NOT EXISTS grids (
  gridid          INTEGER PRIMARY KEY,
  projectid       INTEGER NOT NULL CHECK (projectid > 0),
  name            TEXT NOT NULL,
  version         INTEGER NOT NULL DEFAULT 1,
  created_at      TEXT NOT NULL DEFAULT (DATETIME('now')),
  UNIQUE (uid, code)
);
