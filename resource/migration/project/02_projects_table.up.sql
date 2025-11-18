CREATE TABLE IF NOT EXISTS projects (
  projectid       INTEGER PRIMARY KEY,
  uid             INTEGER NOT NULL CHECK (uid > 0),
  code            TEXT,
  company         TEXT,
  client          TEXT,
  project         TEXT,
  description     TEXT,
  professional    TEXT,
  supervisor      TEXT,
  version         INTEGER NOT NULL DEFAULT 1,
  created_at      TEXT NOT NULL DEFAULT (DATETIME('now')),
  UNIQUE (uid, code)
);
