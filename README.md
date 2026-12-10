# HALIC (High Availability Lossless Image Compression)
HALIC is a lossless image format that offers very fast encoding and decoding and minimal memory consumption.

1.0.0 version now uses SIMD and the entropy encoder is rANS.

Six levels: -0 is the fastest, -5 gives the smallest file. The default -2 balances speed and size.

Fast decompression at every level: Even at the highest level, decompression takes less time than compression.

8 and 16 bit: Grayscale, RGB, and transparency channel images.

Common formats: Reads and writes PPM, PGM, PNM, PAM, PNG, and BMP. Levels are adjustable in PNG output.

Multi-core support: Both compression and decompression can use multiple cores (up to 64 threads). The output is the same regardless of the number of cores. The default is single thread. Since processing speeds are high at lower levels, the effect of thread usage may not be significant.

Batch processing: processes folders and subfolders with a single command.

Integrity check: Checksums are performed on each file (XXH3 per block). The test command checks the file without writing output. This has a slightly negative impact on speed.

Minimum memory usage: Images are processed in chunks. A 65-megapixel (194 MB) PPM is compressed with approximately 25–30 MB of memory on a single core and decompressed with 20–35 MB. This is actually a disadvantage in terms of compression ratio.

Photography and synthetic images: The most suitable method for the content is automatically selected at each level. However, -3 and above is recommended for screenshots, icons, and drawings. This choice also has a negative speed/compression effect.
