# DualSense Edge — Android 12

Private experimental derivative of the original misakidebugged/Virtual-Xbox-Controller-Android at `a921429ce59bd7609523fc095e4acc878dcc6fd4`. MIT copyright preserved; no other fork code used.

This repository contains the reviewed overlay. CI checks out the pinned original source, applies the overlay and produces a signed, non-debuggable release test APK. The original source is not fully vendored. Android package: com.niafactory.dualsenseedge. Existing app can remain installed, but stop its service before testing this candidate.

Changes: select only the physical Edge (054C:0DF2), require gamepad capabilities and exclusive grab, distinguish generic/native mapping, normalize axes, correct Sony face-button output, emit digital triggers, clear held state on disconnect, expose normalized frame in original Debug screen. Removed Internet and APK install permissions. Existing update UI is not removed and must not be used. Bluetooth only is supported by this candidate; USB, guided calibration, configurable mapping, raw evdev export, stable production signing and actual device validation remain pending.

Default Sony output follows Android 12 AOSP native key layout. Samsung's exact layout is not yet measured. This build is experimental, not a confirmed fix. Use Bluetooth "Any" mode if MAC selection fails. Do not run original and new services simultaneously. The release test signing key is generated in CI, never published or committed, and destroyed after the build. It is not persistent: later builds signed with another key will require uninstalling this candidate. Permanent release signing requires configuring a securely stored key. A release certificate does not guarantee Play Protect acceptance.

Download: Actions > Build Edge Release APK > successful run > artifact. APK is inside the ZIP. No claim of success until CI and physical tests pass.
