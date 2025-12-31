# Changelog

All notable changes to this project will be documented in this file.

## [3.3.0] - 2024-12-31
### Added
- **Hybrid Re-architecture**: Formally separated the codebase into `Go-Implementation` (Distributed) and `C-Implementation` (Local).
- **Go Prioritization**: Re-organized root structure to prioritize the Go-based distributed framework while maintaining the specialized C local engine.
- **Improved Scoping**: Clearly defined the "primary" vs "secondary" roles for each stack in the documentation.

## [3.2.0] - 2024-12-31
### Added
- **Unified Output Architecture**: Consolidated all generated results and execution logs into a centralized `/results` directory.
- **Legacy Archiving**: Migrated deprecated scratchpad files, assignment notes, and early prototypes to a secure `/archive` folder.
- **Enhanced Traceability**: Updated README with a dedicated 'Logs' section providing direct visibility into historical execution data.

## [3.1.0] - 2024-12-30
### Added
- **Professional Release Architecture**: Introduced `DESIGN.md` detailing the threadpool synchronization and SJF scheduling logic.
- **Containerization**: Added `Dockerfile` and `docker-compose.yml` for the Go-based distributed implementation.
- **Portfolio Branding**: Cleaned up the repository root to present a functional, production-ready framework.

## [2.0.0] - 2024-11-15
### Changed
- **Distributed Core**: Implemented the Go-based Master-Worker RPC coordination.
- **Local Optimization**: Refined the C implementation with Shortest Job First (SJF) task scheduling.

## [1.0.0] - 2024-10-01
### Added
- **Initial Implementation**: Core POSIX threadpool and MapReduce partitioning logic.
