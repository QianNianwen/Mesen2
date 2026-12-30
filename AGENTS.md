# Mesen 2 个人维护约定

## 构建与 CI

- **远程构建**：本机无 MSVC/MSBuild，推送到 `QianNianwen/Mesen2` 由 GitHub Actions（`.github/workflows/build.yml`）编译；本地部署拉取 `Mesen (Windows - net8.0 - AoT)` 独立单文件产物（零 .NET 运行时依赖）。
- **Workflow 权限**：修改 `.github/workflows/build.yml` 前先通过 `gh auth refresh -s workflow` 补齐 `workflow` scope，否则推送会被拒；仅改文档时提交信息附带 `[skip ci]` 跳过构建。
- **版本号与发版**：内核版本在 `Core/Shared/EmuSettings.cpp`（数字版本 + `VersionSuffix` 展示后缀 `_qnw`），UI 统一通过 `EmuApi.GetMesenVersionString()` 显示；工程版本在 `UI/UI.csproj`（`Version`/`FileVersion` 纯数字，`InformationalVersion` 带后缀）。推 `v*` 标签触发 `build.yml` 的 `release` job，自动创建 GitHub Release 并上传 `Mesen-<tag>-win-x64.exe`。

## NES Mapper 改造约束

- **`$5000-$5FFF` 扩展 RAM**：通过 `GetMapperRamSize()`（`0x1000`）+ `SetCpuMemoryMapping(0x5000, 0x5FFF, PrgMemoryType::MapperRam, 0, MemoryAccessType::ReadWrite)` 映射。`BaseMapper::Initialize()` 对带电池的 iNES 1.0 非数据库 ROM 会先命中 `romData.WorkRamSize == -1` 将 `_workRamSize` 置 0（绕过 `ForceWorkRamSize()`），使用 `MapperRam` 可保证始终分配、自动随即时存档序列化，且与 `$6000-$7FFF` 8KB 电池存档隔离。
- **新增 Mapper 登记**：新增头文件同步更新三处——`Core/NES/MapperFactory.cpp`、`Core/Core.vcxproj`、`Core/Core.vcxproj.filters`。
- **原版兼容边界**：
  - `MMC3_195`：`_chrRomSize == 0` 时分配 8KB CHR-RAM 供全页映射；`_chrRomSize > 0` 时保持 4KB CHR-RAM（仅页 `0x00..0x03` 映射 RAM）。
  - `MMC3_198`：`_prgSize <= 0xA0000`（640KB 原版卡带）保留 `& 0x4F` 截断；`_prgSize > 0xA0000`（1MB+ 改版）完整透传 Bank 号。

## 无头验证与本地部署

- **无头实测**：使用 `Mesen.exe --testRunner --timeout=15 --debug.scriptWindow.allowIoOsAccess=true <rom.nes> <script.lua>` 跑 Lua 截屏/内存断言。Lua 访问 `io`/`os` 必须显式传 `--debug.scriptWindow.allowIoOsAccess=true`（否则超时返回 `-1`）；`TestRunner` 内置 `DisableSaveSettings = true`，不修改用户 `settings.json`。
- **本地部署路径**：实际模拟器位于 `G:\Games\模拟器\FC\Mesen.exe`（原版备份 `Mesen.exe.bak`），回归测试 ROM 在 `G:\Games\模拟器\FC\ROM\`（如 `吞食天地2蜀汉英雄传.nes`、`吞食天地2东吴英烈传.nes`）。
