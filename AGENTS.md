# AGENTS.md — Quy chuẩn kiến trúc CLI11 (C++20)

- **Framework**: Sử dụng `CLI11` (`CLI::App`, `add_subcommand()`, `add_option()`, `add_flag()`, `CLI::ExitException`, `set_config()`). Cấm tự parse `argc`/`argv` thủ công bằng vòng lặp thô.
- **Thin Entry**: `src/main.cpp` chỉ khởi tạo `CLI::App`, đăng ký global flags (`--json`, `--verbose`, `--quiet`, `--config`), bắt `SIGINT` (exit `130`) và điều hướng subcommands.
- **Cô lập Command**: Mỗi lệnh đặt trong `src/commands/<name>/` gồm `<name>_command`, `<name>_schemas` (validate fail-fast), `<name>_service` (logic thuần).
- **Cấm Exit trong Service**: Tuyệt đối không gọi `std::exit()` trong `src/commands/*/.*_service.*` hoặc `src/lib/*`. Ném exception để `main.cpp` xử lý.
- **Tách `stdout` và `stderr`**: Dữ liệu chính (`--json`, output bảng, completion script) xuất ra `stdout`; log, cảnh báo, lỗi xuất ra `stderr`.
- **CI & No-Color**: Tôn trọng `NO_COLOR=1`, `CI=true`, `--json` (không mã màu ANSI), `--yes` / `--no-input` (bỏ qua prompt).
- **POSIX Exit Codes**: `0` thành công, `1` lỗi runtime, `2` sai cú pháp/validate input, `130` Ctrl+C (`SIGINT`).
- **Config Precedence**: `CLI Flags > OS Env > .env > Local config (.cli11clirc / config.toml) > Defaults`, validate fail-fast trong `src/config/env.*`.
- **Quality Gates**: Trước khi commit phải pass `npm run format`, `npm run lint`, `npm run type-check`, `npm run build`, `npm run test` (CTest).
- **Git**: Bắt buộc tuân thủ Conventional Commits (`feat:`, `fix:`, `chore:`, `docs:`, `refactor:`, `test:`).
