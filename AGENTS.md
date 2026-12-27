# CookEngine

## Project rules

- Apply the [Ponytail skill](https://github.com/DietrichGebert/ponytail) at the start of every CookEngine task. In Codex, invoke `$ponytail:ponytail` with its default `full` mode. Reuse existing code and make the smallest complete change that meets the task's requirements and verification steps.
- Before creating or amending a commit, use `$lean-code-review` to review the full diff that the resulting commit will contain. If the review identifies required fixes, address them, stage the fixes, and rerun the review. Commit only after the final review confirms that no required fixes remain.
- When pushing CookEngine commits, update both `origin` push destinations, `https://github.com/ksorman/CookEngine.git` and `git@gitlab.com:kssamokhvalov/cookengine.git`. Run `git push origin <branch>` and verify both updates.
- Use C++20 and follow `.clang-format` for changed code. Keep exceptions and RTTI disabled for `CookEngine` and its consumers. Use the existing return-value and `spdlog` conventions for errors.
- Keep changes focused. Engine code lives in `engine/src`, Vulkan code and Slang shaders live in `engine/src/renderer`, and `demo/` provides the runnable sample.
- Manage third-party sources through [Dependencies.cmake](engine/cmake/Dependencies.cmake). Pin the upstream commit and archive SHA-256 together. Store build output, logs, and captures under the ignored `build/` directory.
- For renderer changes, trace resource ownership through creation, submission, reuse, and destruction. Check fallible Vulkan calls and account for work still in flight on the graphics and presentation queues.

## Build Demo on Windows

Use an x64 Visual Studio developer shell with CMake 3.22 or newer, Clang, Ninja, and the Vulkan SDK with Slang and Vulkan Validation Layers installed.

```powershell
$buildDir = 'build'
cmake -S . -B $buildDir -G Ninja -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build $buildDir --target Demo
```

Set `$buildDir` to a fresh path under `build/` when switching generators or compilers. The first configuration downloads the pinned source archives. Rerun configuration after editing Slang shaders or assets so CMake refreshes the copies under `$buildDir/engine`. Slang compiles the shaders to SPIR-V when `Demo` starts.

## Verify Vulkan renderer changes

Build `Demo`, then launch it from its output directory, which the sample uses to resolve `../engine/shaders` and `../engine/assets`. Close the window normally to exercise teardown.

```powershell
Push-Location (Join-Path $buildDir 'demo')
try {
    .\Demo.exe 2>&1 | Tee-Object -FilePath 'demo-vulkan.log'
    if ($LASTEXITCODE -ne 0) { throw "Demo exited with code $LASTEXITCODE" }
} finally {
    Pop-Location
}
```

- Check startup, shader compilation, and rendering of the sample scene. Resize the window, minimize and restore it several times, then close it. Confirm that rendering resumes after each restore.
- The engine requests `VK_LAYER_KHRONOS_validation` at instance creation. Check `demo-vulkan.log` for validation errors and record the relevant VUIDs. For changes to barriers, submissions, or resource reuse, enable synchronization validation by adding `khronos_validation.validate_sync = true` to a local `vk_layer_settings.txt` in the launch directory. [Vulkan Validation Layer settings](https://vulkan.lunarg.com/doc/view/latest/windows/khronos_validation_layer.html)
- Take screenshots for application verification only when the user explicitly requests them. For requested before-and-after screenshots, use the same camera and resolution.
- For performance changes, compare GPU timings on the same GPU, driver, scene, and settings. Run the initial smoke test directly before taking a RenderDoc capture. [CookEngine RenderDoc notes](engine/docs/RenderDoc_Issue.md)
- Include the build command, runtime scenarios, and relevant log or capture in the change summary. Mark GPU checks as passed, failed, or skipped, with a reason for each skip. Reproduce suspected pre-existing validation messages against the baseline using the same settings.
