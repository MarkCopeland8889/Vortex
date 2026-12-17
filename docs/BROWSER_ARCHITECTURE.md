# A browser inside the right panel

> Find a sound, audition it and bring it into the song while the arrange window stays usable. A website cannot reach the production assistant or control the audio graph.

## Delivered in 0.3.1

The Browser tab lazily creates an Edge WebView2 child in the Vortex window. The address field accepts HTTP and HTTPS URLs or a search. The initial page is Splice. A star and a bookmark bar share the user's saved sites. Toolbar controls provide history navigation, reload, stop, zoom, copy address, expand and Open in default browser. Switching away hides and mutes the page.

The profile is in StudioData/WebProfile. Library.xml stores bookmarks alongside folder preferences. The package allowlist excludes both. The host disables web messages, host objects, password saving and autofill, denies permission requests and blocks external schemes. User-initiated web links that request a new window reuse the panel. WebView2 manages browser media and downloads independently of song capture and the sample player.

The offline test uses a loopback server and hidden Library panel. A separate live check loads the public Splice homepage. Accounts, paid content and human interaction remain untested.

## Further host work

Compare runtime availability, native parenting, DPI, Direct2D composition, focus, memory and crash recovery with JUCE's supported backend. Keep CEF as an alternate if a measured blocker justifies maintaining a separate Chromium distribution. The browser stays lazy until opened.

## Remaining browsing and download goals

Add a history view, download manager and security information where available. Keep cookies, credentials and history out of the song, backups and tool APIs. Provide separate clearing commands plus profile reset.

Respect sites that require system-browser authentication. Block unnecessary permissions by default and ask explicitly about camera, location, microphone, clipboard, file access and notifications. Keep certificate validation and browser isolation intact.

**Download choices.** Stage an incomplete transfer outside the library. Validate format and size. Offer Save As, project folder, user library or import after explicit selection. Never execute an installer or plug-in automatically. Preserve collisions, cancellation, failure details and reveal-in-folder behavior.

**Acceptance**  
Run playback while a page loads. Resize the panel, switch projects, cancel a download and close the app. Test a failed renderer, a missing runtime, clearing cookies and visiting a page that requests microphone access. No browser audio, download or session data should enter the bounce.

Further reading   [WebView2 APIs](https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/overview-features-apis)

[Plan index](../README.md) · [Requirements](../docs/Coverage.md)
