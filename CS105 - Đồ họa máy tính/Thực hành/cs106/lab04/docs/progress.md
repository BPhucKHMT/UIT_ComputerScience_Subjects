# Progress Log

## 2026-04-06
- Added Electron packaging support so the Vite/Three.js app can be built as a Windows portable `.exe`.
- Added `electron-main.js` to launch the built `dist/index.html` inside a desktop window.
- Updated `package.json` with Electron and `electron-builder` dependencies plus `electron:dev` and `dist:win` scripts.
- Documented the Windows `.exe` build flow in `README.md`.
- Disabled `signAndEditExecutable` to work around Windows symbolic-link permission errors during Electron packaging.
- Moved the Windows `signAndEditExecutable` setting into the correct `win` config block after validation.

## 2026-04-05
- Switched Three.js import in main.js from local source folder to npm package import (`import * as THREE from "three"`).
- Updated package.json scripts to use Vite (`dev`, `build`, `preview`) and enabled ES module mode with `"type": "module"`.
- Installed Vite as dev dependency and validated build successfully via `npm run build`.
- Project now runs without requiring `three.js-dev` in submission package.
- Added root README.md with setup, run, build, preview, and submission notes for Vite + Three.js workflow.
- Rewrote README.md in Vietnamese with diacritics and clearer run/build/submission guidance.
