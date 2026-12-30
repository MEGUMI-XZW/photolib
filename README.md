# photolib

[![CI](https://github.com/<MEGUMI-XZW>/photolib/actions/workflows/ci.yml/badge.svg)](https://github.com/<MEGUMI-XZW>/photolib/actions/workflows/ci.yml)

本地照片库管理工具：扫描本地照片目录，用 SQLite 建立索引，支持时间轴浏览、标签与相册管理、感知哈希去重。

> 当前进度：W1 —— 仓库骨架、数据库 schema v1 与迁移框架、CI。

## 技术栈

- C++20 / CMake 3.21+
- Qt 6.8 LTS（Widgets、Sql、Concurrent、Test）
- SQLite（经 QtSql 的 QSQLITE 驱动）
- GitHub Actions（windows-latest）

## 构建

前置：Visual Studio 2022（MSVC + Windows SDK）、Qt 6.8 MSVC 2022 64-bit、CMake 3.21+。

```powershell
# 只需设置一次（新开终端生效）：
# setx CMAKE_PREFIX_PATH "C:\Qt\6.8.3\msvc2022_64"

cmake --preset default
cmake --build --preset default
ctest --preset default
```

## 目录结构

```
src/db/     数据库连接（每线程独立连接）、schema、迁移框架
src/ui/     Qt Widgets 界面
tests/      Qt Test 用例，ctest 驱动
```

## 路线图

- [x] W1：仓库骨架、CMake、CI、schema v1 与迁移框架
- [ ] W2：并行扫描、EXIF 解析、缩略图生成
- [ ] W3：批量事务导入、索引与 UPSERT
- [ ] W4：时间轴网格
- [ ] W5：dHash 去重、标签与相册、筛选
- [ ] W6：打包发布 v1.0.0

## 许可

MIT，见 [LICENSE](LICENSE)。
