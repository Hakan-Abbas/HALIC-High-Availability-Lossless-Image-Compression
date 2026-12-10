# HALIC High Availability Lossless Image Compression-
HALIC 1.0.0 is ready.
I haven't been able to work on HALIC for a long time. I found some time and motivation and tried to add the things I had noted. Since HALIC is primarily a speed-focused codec, the compression gain has been sacrificed in many places where speed loss is significant. So I left the ends open in terms of both speed and compression. This version now uses SIMD and the entropy encoder is rANS.

    Six levels: -0 is the fastest, -5 gives the smallest file. The default -2 balances speed and size.
    Fast decompression at every level: Even at the highest level, decompression takes less time than compression.
    8 and 16 bit: Grayscale, RGB, and transparency channel images.
    Common formats: Reads and writes PPM, PGM, PNM, PAM, PNG, and BMP. Levels are adjustable in PNG output.
    Multi-core support: Both compression and decompression can use multiple cores (up to 64 threads). The output is the same regardless of the number of cores. The default is single thread. Since processing speeds are high at lower levels, the effect of thread usage may not be significant.
    Batch processing: processes folders and subfolders with a single command.
    Integrity check: Checksums are performed on each file (XXH3 per block). The test command checks the file without writing output. This has a slightly negative impact on speed.
    Minimum memory usage: Images are processed in chunks. A 65-megapixel (194 MB) PPM is compressed with approximately 25–30 MB of memory on a single core and decompressed with 20–35 MB. This is actually a disadvantage in terms of compression ratio.
    Photography and synthetic images: The most suitable method for the content is automatically selected at each level. However, -3 and above is recommended for screenshots, icons, and drawings. This choice also has a negative speed/compression effect.

                 |      LPCB (107)      |      CLIC (303)      |     img100 (100)     |     TOTAL (510)
                 |   Size    Enc    Dec |   Size    Enc    Dec |   Size    Enc    Dec |   Size    Enc    Dec
-----------------+----------------------+----------------------+----------------------+----------------------
HALIC 1.0.0 -5   | 1039.9  11.65   6.93 |  784.7   9.59   6.25 |  403.3   3.91   2.44 | 2227.9  25.15  15.62
HALIC 1.0.0 -4   | 1052.1   9.27   5.83 |  796.8   8.03   5.39 |  407.7   3.24   2.13 | 2256.6  20.54  13.35
HALIC 1.0.0 -3   | 1075.7   8.27   5.33 |  807.3   7.40   5.08 |  411.5   2.95   1.99 | 2294.6  18.62  12.40
HALIC 1.0.0 -2   | 1088.3   6.68   5.14 |  814.2   6.06   4.75 |  415.7   2.43   1.88 | 2318.2  15.17  11.77
HALIC 1.0.0 -1   | 1170.8   5.33   3.84 |  863.7   5.17   3.88 |  425.8   2.06   1.51 | 2460.2  12.56   9.23
HALIC 0.7.2      | 1198.9   6.85  11.37 |  881.7   6.51   9.45 |  432.0   2.50   3.45 | 2512.5  15.86  24.27
HALIC 1.0.0 -0   | 1219.7   4.14   3.71 |  895.0   4.36   3.76 |  445.0   1.73   1.48 | 2559.8  10.23   8.95
HALIC 0.7.2 FAST | 1290.9   4.22   9.02 |  922.2   4.69   8.06 |  471.8   1.64   2.99 | 2684.8  10.55  20.07
-----------------+----------------------+----------------------+----------------------+----------------------
Original         | 3462.6      -      - | 2457.4      -      - | 1000.5      -      - | 6920.5      -      -

Size in MB, encoding / decoding time in seconds. Single thread, AMD Ryzen 5 9600X, file reading and writing included.
