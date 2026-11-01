#!/usr/bin/env python3
"""Create a valid /data/system/recoverablekeystore.db for the A11 bring-up.

LockSettingsService constructs RecoverableKeyStoreManager, whose CleanupManager
calls RecoverableKeyStoreDb.getUserSerialNumbers().  SQLiteOpenHelper opens the
helper with getReadableDatabase(), which opens read-only: if the file is
missing the constructor throws SQLiteCantOpenDatabaseException and
LockSettingsService fails to start (which later matters for TrustManagerService
at boot phase 500).

The schema below mirrors RecoverableKeyStoreDbHelper (DATABASE_VERSION=6) and
the RecoverableKeyStoreDbContract table/column names.
"""
import os
import sqlite3
import sys

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)),
                   "out", "recoverablekeystore.db")

SCHEMA = """
CREATE TABLE keys(
    _id INTEGER PRIMARY KEY,
    user_id INTEGER,
    uid INTEGER,
    alias TEXT,
    nonce BLOB,
    wrapped_key BLOB,
    platform_key_generation_id INTEGER,
    last_synced_at INTEGER,
    recovery_status INTEGER,
    key_metadata BLOB,
    UNIQUE(uid, alias));

CREATE TABLE user_metadata(
    _id INTEGER PRIMARY KEY,
    user_id INTEGER UNIQUE,
    platform_key_generation_id INTEGER,
    user_serial_number INTEGER DEFAULT -1);

CREATE TABLE recovery_service_metadata(
    _id INTEGER PRIMARY KEY,
    user_id INTEGER,
    uid INTEGER,
    snapshot_version INTEGER,
    should_create_snapshot INTEGER,
    active_root_of_trust TEXT,
    public_key BLOB,
    cert_path BLOB,
    cert_serial INTEGER,
    secret_types TEXT,
    counter_id INTEGER,
    server_params BLOB,
    UNIQUE(user_id, uid));

CREATE TABLE root_of_trust(
    _id INTEGER PRIMARY KEY,
    user_id INTEGER,
    uid INTEGER,
    root_alias TEXT,
    cert_path BLOB,
    cert_serial INTEGER,
    UNIQUE(user_id, uid, root_alias));
"""


def main():
    if os.path.exists(OUT):
        os.remove(OUT)
    db = sqlite3.connect(OUT)
    db.executescript(SCHEMA)
    db.execute("PRAGMA user_version = 6")
    db.commit()
    version = db.execute("PRAGMA user_version").fetchone()[0]
    tables = [r[0] for r in db.execute(
        "SELECT name FROM sqlite_master WHERE type='table' ORDER BY name")]
    db.close()
    print("wrote", OUT, os.path.getsize(OUT))
    print("user_version", version)
    print("tables", tables)


if __name__ == "__main__":
    main()
