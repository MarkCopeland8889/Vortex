# A browser inside the right panel

> Find a sound, audition it and bring it into the song while the arrange window stays usable. A website cannot reach the production assistant or control the audio graph.

## Host choice

Prototype WebView2 in an isolated right-hand panel on Windows. Compare runtime availability, native parenting, DPI, Direct2D composition, focus, memory and crash recovery with JUCE's supported backend. Keep CEF as an alternate if a measured blocker justifies maintaining a separate Chromium distribution. The browser stays lazy until opened.

## Browsing and downloads

Support addresses and search, back, forward, home, reload, stop, title, bookmarks, history, download manager, security information where available and Open Externally. Preserve supported sessions in a new, isolated Vortex profile. Keep cookies, credentials and history out of the song, backups and tool APIs. Provide separate clearing commands plus profile reset.

Respect sites that require system-browser authentication. Block unnecessary permissions by default and ask explicitly about camera, location, microphone, clipboard, file access and notifications. Keep certificate validation and browser isolation intact.

**Download choices.** Stage an incomplete transfer outside the library. Validate format and size. Offer Save As, project folder, user library or import after explicit selection. Never execute an installer or plug-in automatically. Preserve collisions, cancellation, failure details and reveal-in-folder behavior.

**Acceptance**  
Run playback while a page loads. Resize the panel, switch projects, cancel a download and close the app. Test a failed renderer, a missing runtime, clearing cookies and visiting a page that requests microphone access. No browser audio, download or session data should enter the bounce.

Further reading   [WebView2 APIs](https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/overview-features-apis)

[Plan index](../README.md) · [Requirements](../docs/Coverage.md)
