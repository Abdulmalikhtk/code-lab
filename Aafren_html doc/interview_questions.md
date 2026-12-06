# Interview Questions: Android Platform Audio / Bluetooth / C++ Systems Engineer

Tailored to experience in Android platform audio on embedded devices, Bluetooth audio, native crash
debugging and C++. ★ = most likely for this profile.

> In interviews, describe your work generically. Never mention internal product codenames, task numbers,
> internal tool names or unreleased hardware.

Study companions in this folder:
- `android_layers_guide.html` covers sections 2-7 (Audio Stack, Binder & AIDL, Audio Kernel & DSP, Debugging).
- `cpp_complete_course.html` covers sections 8-10 (C++, concurrency, DSA and coding problems).

---

## 1. Your own projects (prepare these first)

Interviewers spend 30-50% of the time on your past work. Prepare 5 stories in STAR format
(Situation, Task, Action, Result), each with numbers.

1. ★ "Walk me through the hardest bug you fixed." Example: the audioserver crash where a binder call
   blocked more than 5 s behind a mutex convoy, and how you reproduced it deterministically.
2. ★ "Tell me about a Bluetooth issue you root-caused." Example: the SDP channel leak that made the phone
   stop sending AVRCP play status, found from btsnoop logs.
3. ★ "Tell me about a performance or latency improvement." Example: first-audio latency after resume went
   from 273 ms to 125 ms by protecting memory, or the latency A/B testing.
4. "Tell me about a race condition you fixed." Example: the teardown-while-busy race, or the call-audio vs
   sensor-event race.
5. "Tell me about a fix where you worked with a chip vendor." Example: the vendor HAL patch you verified on
   two devices.
6. "How do you test audio changes?" Cover E2E automation, A/B on the same device, and stress runs.
7. "Tell me about a disagreement with a reviewer or team, and how you resolved it."
8. "What would you do differently in one of these projects?"

---

## 2. Android audio framework (they will go deep here)

9. ★ Explain the full path of `AudioTrack.write()` from the app to the speaker.
10. ★ What do AudioFlinger and AudioPolicyService/Manager each do?
11. ★ What is an underrun (xrun)? What causes one, and how do you debug it?
12. ★ Explain buffer size, period size, frames, sample rate and latency. Calculate: at 48 kHz, how many
    frames are in 10 ms? (480)
13. ★ What is AAudio? Explain MMAP / exclusive mode and why it is low latency.
14. Explain the MixerThread, FastMixer, DirectOutputThread, OffloadThread and MMAP thread.
15. What is a fast track, and when does the system deny one?
16. ★ How does audio routing work? Cover strategies, attributes, devices, and `audio_policy_configuration.xml`.
17. ★ Audio focus vs ducking: who implements what, and what changed in Android 12?
18. How do volume curves, stream types and volume groups work?
19. How does a notification sound or earcon play with low latency while music is playing?
20. What is compress offload, and when would you use it?
21. How do audio effects work (pre/post-processing, AEC, NS)?
22. What does `dumpsys media.audio_flinger` / `media.audio_policy` show, and how do you use it?
23. How does audio capture work, and what happens when two apps record at once (concurrent capture)?
24. ★ How does call audio routing work (telephony, HFP, voice call stream)?
25. What happens to audio when audioserver crashes, and how does the system recover?
26. What is a TimeCheck timeout in audioserver, and how do you root-cause one?

## 3. Audio HAL, ALSA and DSP

27. ★ What does the audio HAL interface look like? Cover `openOutputStream`, `write`, `standby`, and AIDL
    vs HIDL audio HAL.
28. ★ ALSA basics: card, device, PCM, `hw_params`, `sw_params`, and `pcm_open`/`pcm_write` in tinyalsa.
29. ASoC: machine, platform and codec drivers, DAI links, and DAPM.
30. ★ What is mixer_paths.xml, and how does audio_route apply a path?
31. Why offload audio to a DSP? What are the power and latency trade-offs?
32. How does the CPU talk to the DSP (shared memory, FastRPC, IPC/GPR)? Answer at a public level.
33. How do you detect gaps or glitches in a DSP pipeline (timestamps, counters)?
34. What is I2S/TDM? What are clocks such as MCLK, BCLK and LRCLK?
35. How does wake-word detection run in always-on low power?
36. Fixed-point vs floating-point; what is Q15?

## 4. Bluetooth audio (strong area)

37. ★ Explain A2DP vs HFP vs LE Audio and when each is used.
38. ★ What is SCO/eSCO? What is the HFP codec negotiation flow (AT+BAC, AT+BCS, CVSD vs mSBC)?
39. ★ What is AVRCP? Cover play status, absolute volume, and the TG and CT roles.
40. What is SDP, and what happens if SDP channels leak?
41. ★ How do you read a btsnoop/HCI log? Which tools do you use?
42. How does audio switch between A2DP and HFP when a call starts?
43. Why does audio stutter over A2DP? Cover RF, bitrate, and buffer underrun.
44. What happens when one phone connects to two devices (multipoint)?
45. Who controls the volume, the phone or the headset (absolute volume)?

## 5. Binder, AIDL, HAL and system services

46. ★ How does Binder work? Cover the one-copy mmap, proxy/stub, and ServiceManager.
47. ★ What are oneway calls, and when are they dangerous?
48. ★ How can binder calls cause a deadlock or ANR? How do you find the blocked thread?
49. What is the binder thread pool limit, and what happens when it is exhausted?
50. What is a death notification (`linkToDeath`)?
51. AIDL vs HIDL; what are stable AIDL and VINTF?
52. How do you write and register a new AIDL HAL service?
53. What is `TransactionTooLargeException`?
54. How does an app get a system service (`getSystemService`)?

## 6. Debugging, crashes and performance (very likely)

55. ★ How do you read a tombstone? Cover symbolization (addr2line, ndk-stack, symbol files).
56. ★ SIGSEGV vs SIGABRT: what does each mean, and what are typical causes?
57. ★ How do you debug a hang or deadlock? Cover `debuggerd -b`, stack dumps, and mutex owners.
58. ★ How do you use Perfetto/systrace for an audio glitch or a latency problem?
59. How do you find a memory leak in a native process (heapprofd, malloc debug, showmap)?
60. What are major vs minor page faults, and why do they hurt audio after resume?
61. What are cgroups and `memory.min`, and why protect audioserver memory?
62. How do you debug an ANR?
63. How do you replace a library on a device without a full flash (adb remount, bind mount)?
64. How do you investigate a field crash when you can't reproduce it?
65. What is HWASan/ASan, and what bugs does it catch?
66. How do you prove a fix works (A/B testing, a repro rate such as 4/11 vs 0/12, statistics)?

## 7. Linux and OS

67. ★ Process vs thread; what does `fork` share?
68. ★ What happens during a system call?
69. Virtual memory, page tables, mmap, and copy-on-write.
70. ★ Scheduling: CFS, priorities, SCHED_FIFO for audio threads, and priority inversion.
71. IPC options: pipes, sockets, shared memory, Binder.
72. Signals; what is safe in a signal handler?
73. ★ Interrupt top half vs bottom half; spinlock vs mutex.
74. Character drivers and `ioctl` (`_IOW`/`_IOR`, `copy_from_user`).
75. Device tree basics.
76. What do the boot flow, init.rc and SELinux denials look like, and how do you fix an avc denial?
77. What is wakelock/suspend, and how does audio keep the CPU awake?

## 8. C++ (high frequency)

78. ★ RAII, and why audio code uses `lock_guard`, `unique_fd` or smart pointers.
79. ★ `unique_ptr` vs `shared_ptr` vs `weak_ptr`; when do cycles leak?
80. ★ Move semantics, rvalue references, `std::move` vs `std::forward`.
81. ★ Virtual functions, the vtable, and why a base class needs a virtual destructor.
82. Rule of 3/5/0.
83. ★ Object lifetime bugs: dangling pointer, use-after-free, destruction order.
84. `const` correctness and `mutable`.
85. Templates basics; what is SFINAE or concepts?
86. `new`/`delete` vs `malloc`/`free`, placement new.
87. Static vs dynamic linking; `extern "C"` and name mangling.
88. Undefined behaviour examples: signed overflow, out-of-bounds access, data races.
89. STL containers: complexity, and when iterators become invalid.
90. Android-specific C++: `sp<>`/`wp<>` (RefBase), `status_t`, Android logging.
91. Exceptions vs error codes; why Android native code avoids exceptions.

## 9. Concurrency (important for audio)

92. ★ Mutex vs condition variable vs atomic vs semaphore.
93. ★ Write producer-consumer with a condition variable. Then: what is a spurious wakeup?
94. ★ Deadlock: the 4 conditions, and how to prevent it (lock ordering, `std::scoped_lock`).
95. ★ Why must you never take a lock or allocate memory on the real-time audio thread? Answer with
    lock-free ring buffers.
96. Write a lock-free single-producer, single-consumer ring buffer.
97. Memory ordering: acquire/release, and what `volatile` does not do.
98. Priority inversion, and how priority inheritance fixes it.
99. Thread pools, `std::async`, futures.
100. How do you find a data race (TSan, code review, logs)?

## 10. Coding round

- ★ **Linked list:** reverse, reverse in k-groups, detect cycle and find its start, merge two sorted lists,
  merge k sorted lists, remove Nth from end, middle node, palindrome, intersection, copy with random
  pointer, LRU cache.
- ★ **Embedded-style C/C++ (very likely for this role):**
  - circular ring buffer
  - memory pool / allocator
  - bit manipulation: set, clear, toggle, count bits, extract a field
  - your own `strcpy` / `memcpy` / `atoi`
  - endianness check
  - your own `shared_ptr` or `vector`
  - a thread-safe queue
  - print odd/even numbers with two threads
- **Arrays and strings:** two sum, sliding window (longest substring without repeats), merge intervals,
  rotate an array, move zeroes, anagrams.
- **Stack and queue:** valid parentheses, min stack, a queue built from stacks, monotonic stack (next
  greater element).
- **Trees:** traversals, level order, height, lowest common ancestor (LCA), validate a BST.
- **Heap:** top K, Kth largest, median of a stream.
- **Graph:** BFS/DFS, number of islands, topological sort (build or dependency order).
- **Audio-flavoured problems:**
  - mix two PCM buffers with clipping
  - convert sample rate or channels (stereo to mono)
  - compute RMS/peak level
  - detect silence or gaps in a timestamp stream
  - a jitter buffer

## 11. System design (platform / embedded style)

101. ★ Design an audio focus and ducking manager for a device with music, calls, assistant and notifications.
102. ★ Design a low-latency sound-effect (earcon) service.
103. Design audio routing for a device with a speaker, BT headset and USB that switches automatically.
104. Design a crash or telemetry pipeline from devices to a dashboard.
105. Design a background service that survives process death and reboots.
106. Design power management for an always-on wake-word feature.
107. How would you design an OTA-safe update for a HAL or library (A/B, rollback)?
108. Design a logging system that doesn't block real-time threads.

## 12. Behavioral

109. ★ Why are you leaving? Keep it positive: growth, new scope.
110. ★ Tell me about a time you owned a problem end to end.
111. A time you delivered under pressure or a launch deadline.
112. A time you were wrong, and what you learned.
113. How do you handle unclear requirements?
114. How do you work with other teams or vendors?
115. A time you mentored someone or improved team process (tools, automation, test plans).
116. What questions do you have for us? Prepare 3.

---

## Linked list: full question bank

### A. Basics
1. Insert at head / tail / position k.
2. Delete by value / by position / the head.
3. Search for a value.
4. Find the length (iterative and recursive).
5. Print forward and backward.
6. Free the whole list without leaking (save `next` before `delete`).
7. Delete a node when you only have a pointer to it (copy `next` into it; can't work on the last node).
8. Array vs linked list: cache, random access, insert cost.
9. Singly vs doubly vs circular: trade-offs and memory per node.

### B. Reversal (most asked)
10. ★ Reverse iteratively (`prev`, `cur`, `next`). O(n) time, O(1) space.
11. Reverse recursively.
12. Reverse between positions m and n.
13. ★ Reverse in groups of k.
14. Swap nodes in pairs.
15. Reverse a doubly linked list.
16. Print in reverse without changing the list.

### C. Fast and slow pointers
17. ★ Find the middle node.
18. ★ Detect a cycle (Floyd's algorithm).
19. ★ Find where the cycle starts.
20. Find the length of the cycle.
21. Remove the cycle.
22. Kth node from the end.
23. ★ Remove the Nth node from the end in one pass.
24. ★ Is the list a palindrome? (middle, reverse the second half, compare, restore)
25. Happy Number / Find the Duplicate Number (Floyd's algorithm on arrays).

### D. Merging and splitting
26. ★ Merge two sorted lists (dummy node).
27. ★ Merge k sorted lists (min-heap O(N log k), or divide and conquer).
28. Sort a linked list with merge sort (and why not quicksort).
29. Insertion sort on a list.
30. Split into two halves.
31. Split alternating nodes into two lists.
32. Odd-even list.
33. Partition around x, keeping relative order.
34. Rotate the list right by k.
35. Reorder list: L0 -> Ln -> L1 -> Ln-1.

### E. Two lists together
36. ★ Intersection point of two lists.
37. ★ Add two numbers stored as lists (digits in reverse order).
38. Add two numbers with the most significant digit first.
39. Are two lists identical?
40. Intersection or union of two sorted lists.
41. Subtract or multiply two numbers stored as lists.

### F. Duplicates and removal
42. Remove duplicates from a sorted list.
43. Remove all nodes that have duplicates (Remove Duplicates II).
44. Remove duplicates from an unsorted list.
45. Remove all nodes with value == val.
46. Delete every node whose right side has a greater value.
47. Delete N nodes after every M nodes.

### G. Advanced and design
48. ★ Copy a list with random pointers.
49. Flatten a multilevel doubly linked list.
50. Flatten a list of sorted down-lists.
51. ★ LRU cache (hash map + doubly linked list, O(1) get/put).
52. LFU cache.
53. Design a linked list class (MyLinkedList).
54. Browser history / undo-redo with a doubly linked list.
55. Skip list.
56. Convert a sorted list to a balanced BST.
57. Convert a binary tree to a doubly linked list.
58. Josephus problem with a circular list.
59. Insert into a sorted circular list.
60. Split a circular list into two halves.

### H. C/C++ and systems
61. Write a list in C with `malloc`/`free`; find the memory leak in a given version.
62. ★ Why pass `Node**` or `Node*&` to insert-at-head?
63. A list built with `std::unique_ptr<Node>`: why does destroying a long list overflow the stack?
64. Rule of 3/5 for a list class.
65. Write an iterator for your list.
66. `std::list` vs `std::forward_list` vs `std::vector`: invalidation, `splice`, cache.
67. Thread-safe linked list: a single mutex vs hand-over-hand locking.
68. Lock-free stack or list: CAS and the ABA problem.
69. ★ Linux kernel `struct list_head` and `container_of`.
70. Intrusive vs non-intrusive lists.
71. XOR linked list.
72. Linked list in a fixed array / memory pool / free list (no `malloc`).
73. Detect a cycle in a list stored with offsets (disk or shared memory).

### I. Concept questions
74. Time complexity of every operation for singly, doubly and circular lists.
75. Why linked lists are cache-unfriendly.
76. When to use a dummy (sentinel) node.
77. Why binary search is a poor fit for a linked list.
78. Edge cases: empty list, one node, two nodes, head or tail operations, a cycle, a very long list.

**Master these six first:** reverse (10, 13), detect cycle and find its start (18, 19), merge two and k
sorted lists (26, 27), remove Nth from end (23), copy with random pointer (48), LRU cache (51).

---

## Study order

1. Your 5 project stories (section 1), each with numbers.
2. Audio framework and BT (sections 2-4): the strongest selling point.
3. C++ and concurrency (sections 8-9) plus embedded coding problems (section 10).
4. Debugging (section 6): real crash and hang stories.
5. Binder, Linux, system design and behavioral.
