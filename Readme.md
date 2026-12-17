
# MiniDB - Database Management System

## Overview
MiniDB is a modular database management application
developed using the C programming language.

## Features
- Add database records
- Display stored records
- Search records by ID
- Update existing records
- Delete records
- Sort records by ID
- Search records by name
- Calculate database statistics
- Save and load records using file handling

## Technologies
- C
- GCC Compiler
- Visual Studio Code
- Standard C Library

## Compilation
gcc -Wall -Wextra -std=c11 main.c database.c file_handler.c statistics.c -o minidb.exe

## Execution
.\minidb.exe

## Storage
Records are stored in records.dat.

## Project Structure
- main.c
- database.c
- database.h
- file_handler.c
- file_handler.h
- statistics.c
- statistics.h
- records.dat
