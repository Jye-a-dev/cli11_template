# cli11_template (`cli11cli`)

Template CLI C++20 chuẩn Production-ready sử dụng **CLI11**, tối ưu cho cả làm việc Solo lẫn Team (`git clone` -> cấu hình `.env` -> build & cài global command -> chạy CLI ngay).

## Tech Stack

| Thành phần         | Phiên bản / Chuẩn                          | Ghi chú                             |
| ------------------ | ------------------------------------------ | ----------------------------------- |
| Ngôn ngữ           | C++20                                      | `-Wall -Wextra -Wpedantic -Werror`  |
| CLI Framework      | `CLI11` `v2.7.2`                           | FetchContent (khóa tag `v2.7.2`)    |
| Build System       | `CMake` `>= 3.24` + `Ninja`                | `CMakePresets.json` + `CTest`       |
| Formatter / Linter | `clang-format`, `clang-tidy`, `Prettier`   | Kiểm tra tự động qua `npm run lint` |
| Git Hooks          | `Husky` `v9+`, `lint-staged`, `Commitlint` | Chuẩn Conventional Commits          |

## Yêu cầu hệ thống

- CMake `>= 3.24`, Ninja, trình biên dịch hỗ trợ C++20 (`g++ >= 12`, `clang++ >= 15`, hoặc MSVC 2022)
- `clang-format`, `clang-tidy`
- Node.js `v22` (`.nvmrc`) & `npm`

## Quick Start

```bash
cp .env.example .env
npm install
npm run build
npm run test
```

### Cài đặt Global Command (`cli11cli`)

**Windows (PowerShell):**

```powershell
./scripts/install.ps1
cli11cli --help
```

**Linux / macOS:**

```bash
./scripts/install.sh
cli11cli --help
```

## Commands & Flags

| Lệnh / Cờ                                                        | Mô tả                                                        |
| ---------------------------------------------------------------- | ------------------------------------------------------------ |
| `cli11cli --help`                                                | Hiển thị hướng dẫn sử dụng                                   |
| `cli11cli --version`                                             | Hiển thị phiên bản động từ `CMakeLists.txt` (`1.0.0`)        |
| `cli11cli --json`                                                | Xuất kết quả JSON thuần ra `stdout` (không mã màu ANSI)      |
| `cli11cli -v, --verbose`                                         | Bật log chi tiết ra `stderr`                                 |
| `cli11cli -q, --quiet`                                           | Ẩn thông báo trạng thái không phải lỗi trên `stderr`         |
| `cli11cli --config <file>`                                       | Nạp file cấu hình cục bộ (`.cli11clirc`, `config.toml`, INI) |
| `cli11cli example [-n name] [-c count] [-y\|--yes] [--no-input]` | Chạy lệnh mẫu với validate fail-fast và service thuần        |
| `cli11cli completion <bash\|zsh\|fish\|powershell>`              | Sinh script autocomplete cho shell tương ứng                 |

## Ví dụ sử dụng

```bash
# Xuất JSON thuần qua Unix pipe
cli11cli example --name alice --count 2 --json | jq

# Chạy ở chế độ không màu (CI / POSIX)
NO_COLOR=1 cli11cli example --yes

# Cài đặt autocomplete cho PowerShell
cli11cli completion powershell | Out-String | Invoke-Expression
```

## Biến môi trường (`.env`) & Thứ tự ưu tiên Config

Thứ tự ưu tiên cấu hình (từ cao xuống thấp):

`CLI Flags (--flag) > OS Env > .env > Local config (.cli11clirc / config.toml) > Defaults`

| Biến           | Giá trị hợp lệ                             | Mặc định                    |
| -------------- | ------------------------------------------ | --------------------------- |
| `APP_ENV`      | `development`, `staging`, `production`     | `development`               |
| `LOG_LEVEL`    | `debug`, `info`, `warn`, `error`           | `info`                      |
| `API_BASE_URL` | URL bắt đầu bằng `http://` hoặc `https://` | `http://localhost:3000/api` |

## Cấu trúc thư mục

```text
cli11_template/
├── .github/pull_request_template.md
├── .husky/
├── .vscode/
├── scripts/
│   ├── install.ps1
│   └── install.sh
├── src/
│   ├── commands/
│   │   ├── completion/
│   │   └── example/
│   ├── config/
│   ├── lib/
│   └── main.cpp
├── .clang-format
├── .clang-tidy
├── .env.example
├── .gitignore
├── .nvmrc
├── AGENTS.md
├── CLAUDE.md
├── CMakeLists.txt
├── CMakePresets.json
├── package.json
└── README.md
```

## Scripts

- `npm run dev`: Build và chạy `cli11cli`
- `npm run build`: Configure + build Release qua `CMakePresets.json`
- `npm run start`: Chạy binary `./build/cli11cli`
- `npm run type-check`: Kiểm tra biên dịch C++20 (`-Wall -Wextra -Wpedantic -Werror`)
- `npm run lint`: Kiểm tra format (`clang-format --dry-run --Werror` & `prettier --check`)
- `npm run format`: Tự động format code C++, JSON, Markdown
- `npm run test`: Chạy `ctest --preset default --output-on-failure`

## Quy ước Commit (Conventional Commits)

Mọi commit message được kiểm tra bởi `commitlint`:

- `feat: ...` — Tính năng mới
- `fix: ...` — Sửa lỗi
- `chore: ...` — Cấu hình, tooling, dependencies
- `docs: ...` — Cập nhật tài liệu
- `refactor: ...` — Tái cấu trúc code
- `test: ...` — Thêm hoặc sửa test
