# Blockchain-Based Attendance Tracking System

A C implementation of an immutable attendance ledger using a blockchain, SHA-256 hashing, and ECDSA digital signatures. Student IDs are validated against a registry before any record is written.

## Features

- Student registry loaded from `students.txt` at startup
- Genesis block with `previous_hash` set to 64 zeros
- SHA-256 hashes linking each block to the previous one
- ECDSA (P-256) signatures on every block
- Chain validation (hash integrity, linkage, signatures)
- File persistence (`attendance_chain.dat`, PEM key files)
- CLI for marking attendance, viewing records, validation, and tamper demo

## Requirements

- GCC (C11)
- OpenSSL development libraries (`libssl-dev` on Debian/Ubuntu)

```bash
sudo apt update
sudo apt install build-essential libssl-dev
```

## Build

```bash
make
```

`make` compiles all `.c` files into `attendance` and links OpenSSL.

## Run

```bash
./attendance
```

On first run, the program creates a genesis block, generates ECDSA keys, and saves them to `attendance_private.pem` and `attendance_public.pem`.

## CLI Commands

| Command | Description |
|---------|-------------|
| `mark <student_id> <PRESENT\|ABSENT\|LATE>` | Record attendance for a registered student |
| `view` | Display all blocks with signature validity |
| `validate` | Verify hashes, chain linkage, and signatures |
| `tamper <block_index>` | Alter a block without re-hashing (demo only) |
| `help` | Show available commands |
| `quit` | Exit |

## Example Session

```
attendance> mark ALU001 PRESENT
attendance> mark ALU999 PRESENT
ERROR: Student ID not found
attendance> view
attendance> validate
attendance> tamper 1
attendance> validate
Chain validation FAILED.
```

## Project Structure

```
attendance.h          Shared types and API
main.c                CLI entry point
students.c            Registry loading and lookup
blockchain.c          Chain operations and validation
crypto.c              SHA-256 hashing and ECDSA signing
students.txt          Sample student registry
Makefile              Build rules
```

## Author

Denaton Agbikossi
