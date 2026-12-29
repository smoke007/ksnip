# Community build changelog

Community-only changes, one section per release tag. The release workflow
extracts the section matching the tag suffix (for example `community.3`) and
puts it at the top of the GitHub release notes.

## community.5
* New: Manual scrolling screenshot capture mode for Linux X11 and Windows — select a region, scroll, and stitch frames into one image. Includes Pause/Resume, Done, Cancel and a live captured-size status.
* New: Horizontal scrolling capture, `--scrolling` / `-S` command-line option, and single-instance capture-mode support.
* New: Scrolling capture toolbar border, configurable on the Snipping Area settings page ("Show border on scrolling capture toolbar" / "Scrolling capture toolbar border color"); the color defaults to the Snipping Area adorner color and the border can be disabled.
* Fixed: Scrolling capture returns input focus to the window under the selected area, so scrolling works immediately without clicking the application first (Linux X11 and Windows).
* Fixed: Scrolling capture no longer misdetects vertical scrolling as horizontal on sparse or repetitive content.
* Fixed: The snipping selection crosshair is no longer captured in the scrolling screenshot.
* Fixed: Scrolling capture re-baselines if the first frame changes appearance before scrolling begins, instead of getting stuck on the initial frame.
* Verified: Linux Mint and Windows 11 — scrolling capture tested with the community-5-dev2 test builds.

## community.5-dev2
* Fixed: Scrolling capture now returns input focus to the window under the selected area, so scrolling works immediately without clicking the application first (Linux X11 and Windows).
* Fixed: Scrolling capture no longer misdetects vertical scrolling as horizontal on sparse or repetitive content.
* New: Scrolling capture toolbar border with "Show border on scrolling capture toolbar" and "Scrolling capture toolbar border color" settings on the Snipping Area settings page; the color defaults to the Snipping Area adorner color and the border can be disabled.
* Fixed: The snipping selection crosshair is no longer captured in the scrolling screenshot.
* Verified: Linux X11 full flow under Xvfb — 540x830 stitch pixel-identical to the source, focus returned to the target window, border default/disabled/custom color and settings UI checked.
* Verified: Windows 11 (win11vm1) with the published `community.5-dev2` Windows zip — 540x830 vertical stitch pixel-identical to the source, foreground focus returned to the target window, border default/disabled/custom color and Settings dialog controls checked; horizontal capture still produces an 860x300 strip.
* Note: pre-release developer build; the stable channel remains on `community-4`.

## community.5-dev
* New: Manual scrolling screenshot capture mode for Linux X11 and Windows — select a region, scroll, and stitch frames into one image. Includes Pause/Resume, Done, Cancel and live captured-size status.
* New: Horizontal scrolling capture, `--scrolling` / `-S` command-line option, and single-instance capture-mode support.
* Fixed: Scrolling capture re-baselines if the first frame changes appearance before scrolling begins, instead of getting stuck on the initial frame.
* Verified: Windows 11 vertical (560x974), horizontal (890x300), Pause/Resume/Cancel, CLI and single-instance flows; Linux build passes.
* Note: pre-release developer build; the stable channel remains on `community-4`.

## community.4
* New: Live theme switching — changing Application Theme in Settings repaints the running app immediately, including ksnip toolbar and annotation palette icons, without a restart.
* Fixed: Windows native title bar now starts dark in Dark mode, survives an application restart, and follows live theme switches.
* Fixed: AppImage metadata now reports the full community version (`X-AppImage-Version`), so Gear Lever shows `1.11.0+community.4` instead of `1.11.0`.
* Verified: `community-4-rc1` AppImage tested on Linux Mint; live theme switching and the dark title bar verified on Windows 11 with the portable zip.

## community.4-rc1
* New: Live theme switching — changing Application Theme in Settings repaints the running app immediately, including ksnip toolbar and annotation palette icons, without a restart.
* Fixed: Windows native title bar now starts dark in Dark mode, survives an application restart, and follows live theme switches.
* Fixed: AppImage metadata now reports the full community version (`X-AppImage-Version`), so Gear Lever shows `1.11.0+community.4-rc1` instead of `1.11.0`.
* Note: pre-release test build; the stable channel remains on `community-3`.

## community.3
* Fixed: Windows rectangle capture overlay was zoomed in at display scaling above 100% (150% reproduced); the overlay now uses the logical desktop geometry. ([#966](https://github.com/ksnip/ksnip/issues/966), [#1023](https://github.com/ksnip/ksnip/issues/1023))
* Verified: 100%, 125% and 150% Windows scaling on a 2560x1295 display.

## community.2
* New: Windows version metadata — FileVersion `1.11.0`, ProductVersion `1.11.0-community.2`, visible in Explorer → Properties → Details.
* New: Combined `SHA256SUMS` now covers the Windows zip and both AppImages.
* Changed: About dialog bug-report link points to this fork's issues page; smoke007 is credited under Contributors.
* Fixed: Embedded build suffix now matches the artifact name (no more `-continuous` inside release builds).
* Changed: Download links use the stable `releases/latest/download` URL, so they always point at the newest build.

## community.1
* New: Application Theme setting with System, Light and Dark color schemes.
* New: On Windows, the System theme follows the Windows dark-mode setting; the window frame uses a dark appearance in dark mode.
* Changed: Require kColorPicker 0.3.1 to match kImageAnnotator 0.7.1 minimum.
* New: First community build — Linux AppImage and Windows portable zip.
* Based on upstream ksnip 1.11.0.
* Verified: Linux Mint 22 AppImage launches and runs; Windows 11 portable zip extracts and runs.
