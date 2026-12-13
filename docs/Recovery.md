# Failure should cost seconds of work

> Plan for a bad plug-in, interrupted save and full disk before the first valuable recording. No recovery test should involve your real songs.

## Save and reopen

Write a schema version, project ID, revision, content index and checksums. Keep large assets outside the document. Store opaque plug-in state separately with format, maker and class ID, version, hash and an editable fallback parameter map. Preserve unknown future fields where safe. Refuse writes from an older parser that cannot preserve them.

**Atomic update.** Append reversible transactions to a journal, snapshot on a worker, flush a same-volume temporary file, check deserialization and dependencies, then replace atomically with a last-good copy. Only retire acknowledged journal entries. Never write over the only good version. Keep periodic rolling snapshots with user-adjustable retention and disk budget.

**Recovery.** On a test crash, offer the last verified snapshot and a preview of valid journal entries in a new copy. Rejoin recoverable capture fragments at their timestamps. Skip a corrupt tail. Switch to safe mode if a plug-in repeatedly fails. Retain unavailable devices and settings for relinking.

## Treat file data as untrusted

Validate sizes, finite values, unique IDs, asset paths, channel layouts, package expansion, sample lengths, hashes, recursion depth, graph dependencies and supported schema. Never invoke a plug-in path straight from a file. Require a known class in the verified index or informed opt-in.

Keep the application layout and device settings separate from project-specific track heights and lanes. Browser sessions, provider credentials and access tokens never enter project packages, backups, diagnostics or portable presets.

**Acceptance**  
Interrupt each save step, truncate a journal, corrupt a state blob, duplicate the project title, unplug storage and restore a clean checkout. Measure lost work. Never claim legacy Vortex compatibility.

Further reading   [JUCE 9.0.7](https://github.com/juce-framework/JUCE/blob/9.0.7/LICENSE.md)

[Plan index](../README.md) · [Requirements](../docs/Coverage.md)
