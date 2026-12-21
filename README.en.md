# krkrsdl3 (Mikage fork)

[简体中文](README.md) · English

A fork of the [krkrsdl3](https://github.com/krkrsdl3/krkrsdl3) engine core, used as the KiriKiri runtime of the iOS visual novel player [Mikage Next](https://github.com/Mikage-Next/Mikage-Next). This repository holds the engine source only; it builds through [krkrsdl3_build](https://github.com/Mikage-Next/krkrsdl3_build) (as the `cpp/` submodule).

Development happens on `mikage`, which is what Mikage Next `main` uses. `main` tracks upstream.

## Changes

- Runs inside a host iOS app as a framework. Games can be started and switched many times in one process; `System.exit` and script errors end only the current game.
- A Metal render backend. Common layer composition, transforms and extrans transitions run on the GPU; anything unsupported falls back to software.
- The E-mote resource cache is sized by device memory and cleared on low memory.
- The host can skip chosen movies and read diagnostics such as frame times and layer work.

## License

- Upstream code keeps the KiriKiri / Kirikiri Z license and the krkrsdl3 supplementary clause; see [LICENSE](LICENSE).
- Code written for Mikage is GPL-3.0-or-later, and the `mikage` branch as a whole is distributed under it. Full text in [LICENSE-GPL-3.0](LICENSE-GPL-3.0); the file list is in [MIKAGE-NOTICE.md](MIKAGE-NOTICE.md).
- Part of the span blend shaders in `core/render/backend/` derive from plutovg (MIT); see [MetalSpanComposite-LICENSE.txt](core/render/backend/MetalSpanComposite-LICENSE.txt).
