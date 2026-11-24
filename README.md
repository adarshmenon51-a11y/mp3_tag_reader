# MP3 Tag Reader and Editor

A command-line application written in **C** to read and edit metadata stored in MP3 files. The program can display common ID3 text fields and update a selected field without rewriting the audio data intentionally handled as the remainder of the file.

## Features

- **View MP3 metadata** including:
  - Title
  - Artist
  - Album
  - Year
  - Genre
  - Comment
- **Edit metadata** for the supported fields using command-line options.
- Display unrecognized frame IDs encountered by the reader.
- Basic filename checking for an `.mp3` name.
- Help output with command usage and available edit options.
- Binary file processing using standard C file I/O functions.

## Project Structure

```text
MP3-Tag-Reader/
├── main.c       # Command-line argument handling and helper functions
├── view.c       # Reads and displays MP3 metadata frames
├── edit.c       # Updates a selected metadata frame
├── mp3.h        # Function declarations shared across source files
└── sample.mp3   # Sample MP3 file (optional; not required to compile)
```

## Requirements

- A C compiler such as GCC
- An MP3 file to inspect or edit

The project uses standard C headers (`stdio.h`, `string.h`, and `stdlib.h`) and does not require an external MP3 library.

Run the executable:

```bash
./mp3tag -h
```

On Windows with MinGW, run the generated executable as `mp3tag.exe`.

## Usage

### 1. Display help

```bash
./mp3tag -h
```

or

```bash
./mp3tag --help
```

### 2. View MP3 tags

```bash
./mp3tag -v sample.mp3
```

The program opens the file in binary read mode, skips the 10-byte ID3 header, reads metadata frames, and prints the recognized fields with readable labels.

### 3. Edit an MP3 tag

General syntax:

```bash
./mp3tag -e <file.mp3> <option> <new_value>
```

Available edit options:

| Option | Frame ID | Metadata field |
|---|---|---|
| `-t` | `TIT2` | Title |
| `-a` | `TPE1` | Artist |
| `-A` | `TALB` | Album |
| `-y` | `TYER` | Year |
| `-g` or `-G` | `TCON` | Genre |
| `-c` | `COMM` | Comment |

Example — change the title:

```bash
./mp3tag -e sample.mp3 -t "New Song Title"
```

Example — change the artist:

```bash
./mp3tag -e sample.mp3 -a "Example Artist"
```

The edit routine writes a temporary file named `temp.mp3`, copies the processed frames and remaining file bytes, and then uses it to replace the input file. **Keep a backup of the original MP3 before editing.**

## How It Works

### Reading metadata

1. The program receives the MP3 filename through command-line arguments.
2. It performs a basic filename check for `.mp3`.
3. The reader opens the file in binary read mode and seeks past the first 10 bytes.
4. It reads frame identifiers, size bytes, flags, an encoding byte, and the text data.
5. It maps known frame IDs (`TIT2`, `TPE1`, `TALB`, `TYER`, `TCON`, and `COMM`) to readable labels.

### Editing metadata

1. The selected command-line option is mapped to an ID3 frame ID.
2. The input file is opened for binary reading and `temp.mp3` is opened for binary writing.
3. The 10-byte header is copied, and the metadata frames are processed.
4. The selected frame is written with the new text; other processed frames are copied.
5. The remaining bytes are copied to the temporary file.
6. The temporary file is renamed to the original filename after the streams are closed.

## C Concepts Demonstrated

- Command-line arguments: `argc` and `argv`
- Modular programming with multiple `.c` files and a shared header
- Binary file I/O: `fopen`, `fread`, `fwrite`, `fseek`, `fgetc`, and `fputc`
- String handling: `strcmp`, `strcpy`, `strcat`, and `strlen`
- Dynamic memory allocation: `malloc` and `free`
- File operations: `remove` and `rename`
- Byte-order conversion using bitwise operations

## Current Implementation Notes

This project is an educational implementation of MP3 tag reading and editing, not a complete ID3 specification parser. The current source code:

- Processes up to **six metadata frames** in both the view and edit routines.
- Limits displayed text for each frame to **99 bytes**.
- Assumes a simple frame layout containing a 4-byte frame ID, 4-byte size, 2-byte flags, an encoding byte, and text data.
- Uses a basic `.mp3` filename substring check; it does not fully validate the file signature or all ID3 header fields.
- Does not currently provide comprehensive support for every ID3 version, frame type, text encoding, or extended header.

Because the editor uses simplified frame and header handling, verify the output with a separate tag-inspection tool and retain a backup of the original file. Avoid using it on valuable audio files until the size/header handling and error paths have been strengthened.

## Possible Future Improvements

- Parse ID3 headers and frame sizes according to the relevant ID3 version.
- Update the ID3 tag size in the header when the metadata length changes.
- Support variable numbers of frames and additional metadata fields.
- Add robust validation for file reads, writes, frame sizes, and missing frames.
- Improve support for Unicode and different text encodings.
- Add batch editing and a graphical user interface.

## License

No license has been specified for this project. Add a `LICENSE` file if you intend to publish or distribute it with reuse permissions.
