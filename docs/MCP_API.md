# The assistant edits a real project

> “Give the second verse more movement, keep the lead untouched, and let me compare versions.” The user should hear a change and be able to remove it in one action.

## A change the musician can inspect

Read the active project ID and revision, selected verse, locked lead, available patches, timing and routing. Propose changes to specific notes and curves. Show affected tracks, bars and expected side effects. Audition an isolated revision. Accept the selected changes as one transaction or discard them. Reject stale edits after a project switch.

**Tool families.** Inspect time maps, key and hierarchy. Create, rename, move and group tracks. Search verified instruments and effects. Read parameter schemas and slots. Compose, transpose, quantize and analyze real MIDI. Import approved media, adjust edits, expose automation, control transport, start scans and render a preview. Long operations return a job ID.

## Local interface

Use a dedicated stdio MCP helper and authenticated, user-restricted local IPC. Negotiate capabilities. Every mutation includes a session, target project, expected revision, idempotency key, validated batch and bounded arguments. Return a diff, warnings, result IDs, undo ID or a structured error. Contain raw provider credentials outside projects.

**Permissions.** Reads stay scoped. Preview before writing. Require explicit authorization for deletion, external reads, paid generation, uploads, overwrites, microphone use and arbitrary plug-in instantiation. Withhold shell, general filesystem and web-profile access. Treat metadata and web text as data. Keep a redactable audit log.

**Acceptance**  
Refuse the wrong project, a cyclic send and an unknown parameter. Retry an accepted batch without duplicates. Interrupt a render, undo a verse and verify the locked lead and the live callback remain untouched.

Further reading   [MCP tools](https://modelcontextprotocol.io/specification/2025-11-25/server/tools) · [MCP stdio](https://modelcontextprotocol.io/specification/2025-11-25/basic/transports) · [Codex App Server](https://learn.chatgpt.com/docs/app-server)

[Plan index](../README.md) · [Requirements](../docs/Coverage.md)
