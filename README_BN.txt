MYRAA AUDIO DOWNLOADER — C++17 / Qt 6 / Windows 10

গুরুত্বপূর্ণ সীমা:
এই সংস্করণটি সরাসরি HTTP/HTTPS audio-file URL (MP3/WAV/M4A/AAC/FLAC/OGG/OPUS)
ডাউনলোড করে FFmpeg দিয়ে MP3/WAV/M4A-তে রূপান্তর করে। এটি YouTube watch-page
লিংক থেকে stream extract করে না এবং প্ল্যাটফর্মের সীমাবদ্ধতা bypass করে না।
শুধু নিজের বা ডাউনলোডের অনুমতি আছে এমন কনটেন্ট ব্যবহার করুন।

প্রয়োজন:
1) Visual Studio 2022 (Desktop development with C++)
2) Qt 6.x MSVC 2022 64-bit kit
3) CMake 3.21+
4) FFmpeg Windows build-এর ffmpeg.exe

Build:
1) Qt 6 MSVC 2022 64-bit ইনস্টল করুন।
2) Visual Studio Installer-এ Desktop development with C++ নির্বাচন করুন।
3) এই ফোল্ডার Visual Studio 2022-এ Open a local folder দিয়ে খুলুন,
   অথবা Developer PowerShell for VS 2022 ব্যবহার করুন।
4) CMake configure-এ Qt6_DIR সেট করুন, উদাহরণ:
   -DQt6_DIR=C:\Qt\6.x.x\msvc2022_64\lib\cmake\Qt6
5) Build configuration Release নির্বাচন করে Build করুন।

Command line উদাহরণ (Developer PowerShell):
cmake -S . -B build -DCMAKE_PREFIX_PATH="C:\Qt\6.x.x\msvc2022_64"
cmake --build build --config Release

Standalone folder তৈরি:
1) Release exe-টি একটি output folder-এ রাখুন।
2) Qt-এর bin ফোল্ডার থেকে windeployqt চালান:
   windeployqt --release --compiler-runtime path\to\MYRAA_Audio_Downloader.exe
3) FFmpeg-এর ffmpeg.exe একই folder-এ কপি করুন।
4) পুরো folder-টি portable/standalone app হিসেবে বিতরণ করুন।

নোট:
Windows-এ Qt-এর DLL এবং FFmpeg executable ছাড়া একটি একক EXE সাধারণত standalone হয় না।
এই প্রকল্পের Standalone EXE build বলতে প্রয়োজনীয় runtime ফাইলসহ portable app folder বোঝানো হয়েছে।
FFmpeg-এর লাইসেন্স/বিল্ড শর্ত মেনে চলুন।
