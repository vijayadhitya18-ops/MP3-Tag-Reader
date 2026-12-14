# MP3 Tag Reader and Editor

A menu-driven C project for viewing and editing ID3 metadata in MP3 files.

## Features

- View MP3 title, artist, album, year, and genre.
- Display the ID3 version and tag size.
- Edit title, artist, album, year, and genre.
- Read and update ID3 text frames.

## Source Files

- `main.c` – Main menu and program flow.
- `view.c`, `view.h` – Read and display MP3 tag information.
- `edit.c`, `edit.h` – Update selected MP3 tag fields.
- `common.h` – Shared tag-size definition.

## Build

A C compiler such as GCC is required.

```bash
gcc main.c view.c edit.c -o mp3tag
```

## Run

```bash
./mp3tag
```

On Windows, run:

```bash
mp3tag.exe
```

When prompted, enter the MP3 file name or path. Keep the MP3 file in the program's working directory, or provide its path.

## Notes

- Work on a backup copy of an MP3 file before editing its metadata.
- This project focuses on the ID3 tag fields handled by the source code.
