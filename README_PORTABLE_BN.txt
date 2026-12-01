MYRAA AUDIO DOWNLOADER — C++17 PORTABLE EDITION
Windows 10 / Visual Studio 2022 / Qt 6 / CMake / FFmpeg

এই প্রজেক্টটি একটি portable folder তৈরি করে। এটি single-file EXE নয়।
portable ফোল্ডারে EXE, Qt runtime DLL এবং FFmpeg executable থাকবে।

ফিচার:
- Futuristic MYRAA dark/cyan UI
- Direct HTTP/HTTPS audio-file URL download
- MP3, WAV, M4A conversion
- 320/192/128 kbps encoding target (MP3/M4A)
- Output folder selection ও progress indicator

গুরুত্বপূর্ণ সীমা:
এই সংস্করণ direct audio-file URL নেয়। YouTube watch-page URL থেকে stream
extract করে না, login/paywall/DRM বা platform restriction bypass করে না।
শুধু নিজের বা ডাউনলোডের অনুমতি আছে এমন কনটেন্ট ব্যবহার করুন।

প্রয়োজনীয় build tools:
1. Visual Studio 2022 — Desktop development with C++
2. Qt 6.x MSVC 2022 64-bit
3. CMake 3.21 বা নতুন
4. Windows FFmpeg build থেকে ffmpeg.exe

Setup:
1. Qt 6 MSVC 2022 64-bit ইনস্টল করুন।
2. FFmpeg-এর ffmpeg.exe কপি করুন:
   third_party\ffmpeg\ffmpeg.exe
3. Visual Studio 2022 Developer Command Prompt খুলুন।
4. Qt path সেট করুন, উদাহরণ:
   set QT_ROOT=C:\Qt\6.8.3\msvc2022_64
   (নিজের Qt version/path অনুযায়ী বদলাবেন)
5. build_portable.bat চালান।

Output:
portable\
  MYRAA_Audio_Downloader.exe
  Qt6*.dll
  platforms\
  styles\
  imageformats\ (যদি Qt deploy করে)
  ffmpeg.exe
  README.txt

অন্য Windows 10 PC-তে চালানো:
পুরো portable ফোল্ডার কপি করুন। ওই PC-তে Qt বা Python ইনস্টল থাকা লাগবে না।
শুধু EXE আলাদা করে কপি করলে চলবে না।

Bitrate note:
320 kbps হলো output encoding target; নিম্নমানের source audio-কে এতে
আসল high-resolution audio বানানো যায় না। WAV সাধারণত অনেক বড় হয়।

FFmpeg licensing:
আপনার নির্বাচিত FFmpeg build-এর license/redistribution শর্ত যাচাই করুন।
এই ZIP-এ ffmpeg.exe অন্তর্ভুক্ত করা হয়নি।
