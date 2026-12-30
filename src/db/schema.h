#pragma once

namespace photolib::db {

// 当前 schema 版本。每次结构变更 +1，并在 migration.cpp 中追加对应的迁移步骤。
inline constexpr int kSchemaVersion = 1;

// Schema v1：六张表 + 索引。
// 约定：所有语句以分号结尾，迁移执行器按分号拆分逐条执行（语句内不要出现分号）。
inline constexpr const char* kSchemaV1Sql = R"sql(
CREATE TABLE IF NOT EXISTS photos (
    id        INTEGER PRIMARY KEY,
    path      TEXT    NOT NULL UNIQUE,
    file_size INTEGER NOT NULL,
    mtime     INTEGER NOT NULL,
    width     INTEGER,
    height    INTEGER,
    taken_at  INTEGER,
    camera    TEXT,
    dhash     INTEGER,
    status    TEXT    NOT NULL DEFAULT 'active'
);
CREATE INDEX IF NOT EXISTS idx_photos_taken_at ON photos(taken_at);
CREATE INDEX IF NOT EXISTS idx_photos_file_size ON photos(file_size);

CREATE TABLE IF NOT EXISTS exif (
    photo_id INTEGER PRIMARY KEY REFERENCES photos(id) ON DELETE CASCADE,
    iso      INTEGER,
    aperture REAL,
    shutter  TEXT,
    focal    REAL,
    lens     TEXT
);

CREATE TABLE IF NOT EXISTS albums (
    id         INTEGER PRIMARY KEY,
    name       TEXT    NOT NULL UNIQUE,
    created_at INTEGER NOT NULL
);

CREATE TABLE IF NOT EXISTS album_photos (
    album_id INTEGER NOT NULL REFERENCES albums(id) ON DELETE CASCADE,
    photo_id INTEGER NOT NULL REFERENCES photos(id) ON DELETE CASCADE,
    PRIMARY KEY (album_id, photo_id)
);
CREATE INDEX IF NOT EXISTS idx_album_photos_photo ON album_photos(photo_id);

CREATE TABLE IF NOT EXISTS tags (
    id   INTEGER PRIMARY KEY,
    name TEXT NOT NULL UNIQUE
);

CREATE TABLE IF NOT EXISTS photo_tags (
    photo_id INTEGER NOT NULL REFERENCES photos(id) ON DELETE CASCADE,
    tag_id   INTEGER NOT NULL REFERENCES tags(id) ON DELETE CASCADE,
    PRIMARY KEY (photo_id, tag_id)
);
CREATE INDEX IF NOT EXISTS idx_photo_tags_tag ON photo_tags(tag_id, photo_id);
)sql";

} // namespace photolib::db
