# Khalil Media Downloader

A C++17-based media downloader application using yt-dlp.

## Developer
Khalil Etana

## Features
- Video downloading
- Audio extraction (MP3)
- URL validation
- Download progress
- Automatic download directory

## Technologies
- C++17
- Python
- yt-dlp
- FFmpeg

## Requirements
- C++ compiler (Clang or GCC)
- Python
- yt-dlp
- FFmpeg

## Installation on Termux

Install dependencies:

```bash
pkg update && pkg upgrade -y
pkg install clang python ffmpeg -y
python -m pip install -U yt-dlp
clang++ -std=c++17 -Wall -Wextra src/main.cpp -o khalil-downloader
./khalil-downloader
```
