# MP3 Tag Reader and Editor

## 📌 Project Description
The MP3 Tag Reader and Editor is a command-line application developed using C programming. It is used to read, display, and modify metadata information stored in MP3 audio files.

The project works with ID3 tags to access and edit information without modifying the actual audio content.

## 🚀 Features

### 1. MP3 Tag Reader
- Read MP3 file metadata.
- Display song title.
- Display artist name.
- Display album name.
- Display release year.
- Display genre.
- Display comment.

### 2. MP3 Tag Editor
- Edit existing MP3 metadata.
- Modify song title.
- Modify artist name.
- Modify album name.
- Modify release year.
- Modify genre.
- Save updated tag information.

## 🛠️ Technologies Used
- Programming Language: C
- File Handling
- Structures and Pointers
- Dynamic Memory Allocation
- Command Line Arguments
- Bitwise Operations
- ID3 Tag Format (ID3v1 / ID3v2, depending on implementation)

## 📂 Project Structure

```text
MP3_Tag_Reader_Editor/
│
├── main.c
├── mp3_tag_reader.c
├── mp3_tag_reader.h
├── mp3_tag_editor.c
├── mp3_tag_editor.h
└── types.h
```

## ⚙️ Compilation

Compile the project using GCC:

```bash
gcc *.c -o mp3tag
```

## ▶️ Execution

```bash
./mp3tag
```

## 📋 Sample Menu

```text
------ MP3 TAG READER AND EDITOR ------

1. View MP3 File Details
2. Edit MP3 File Details
3. Exit

Enter your choice:
```

## 🎯 Learning Outcomes
- Understanding MP3 file structure.
- Working with ID3 metadata.
- Practicing file operations in C.
- Understanding structures and pointers.
- Implementing reading and editing operations.
- Improving problem-solving skills.

## 👨‍💻 Author
Gundluru Poorna Sai

## 📄 Conclusion
This project provides a simple way to read and edit MP3 metadata using C programming. It helps develop practical knowledge of file handling, pointers, structures, and binary file operations.
