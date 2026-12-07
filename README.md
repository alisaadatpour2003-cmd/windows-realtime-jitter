# Windows Real-Time Loop Benchmark

A Visual C++ prototype for measuring timing in a 1 kHz busy-wait loop. It uses QueryPerformanceCounter, CPU affinity and real-time process priority. Windows scheduler timing is recorded in performance-counter ticks.

- baseline/ is the source extracted from Real_Time/Docs.
- variants/time-critical-thread/ is the distinct archive variant in LINK2R, which adds a time-critical thread priority and changes logging.

Build with the desktop C++ workload in Visual Studio. Review the historical code before executing a time-critical loop. The samples have a known indexing issue at the array limit, so these archived sources do not support published latency claims. Third-party binaries and the unidentified Qt application package remain in the source archive.
