# Two agents, one conversation model

> Authentication, model access, local tools and permission to edit a song are separate states. Display each one honestly.

## Start with local capabilities

Earlier version checks reported Codex CLI 0.163.0 and Antigravity CLI 1.5.30. Recheck executable location, version, help and schemas on the target machine. Allow a custom path and official install instructions. Only show connection success after an actual handshake. No live sign-in was attempted for this review.

**Codex.** Prefer App Server over stdio. Initialize the connection, discover account and model options, start or resume a thread, submit turns, stream permitted progress and handle interrupts and approvals. Use official sign-in. Only fall back to documented JSON execution if its session and authorization behavior has been verified.

**Antigravity.** Use documented print mode with structured streaming, preserve conversation_id and resume the exact conversation. Validate login, compatible models, effort controls, cancellation and project-scoped MCP separately. Never infer access from an installed executable.

## Conversations inside the project

Keep titles, provider ID, model, supported effort, user messages, responses, tool summaries, costs if available and generated attachments in a private local index. Allow new, rename, retry, resume, stop, copy and delete. Preserve context across restarts. Do not expose hidden reasoning. Show only effort values the selected model supports.

Sign-in should use the provider's supported browser or CLI flow. Store app-managed secrets with Windows DPAPI. Local disconnect and account-wide logout require separate actions. Do not read browser sessions or overwrite other MCP entries.

**Acceptance**  
For each provider run the entire 15-step test in F34. Include a real arrangement, follow-up, model setting change, cancellation, restart, correct project binding and clean shutdown. A simulated provider can test errors only.

Further reading   [Codex App Server](https://learn.chatgpt.com/docs/app-server) · [Antigravity CLI](https://antigravity.google/docs/cli/headless/) · [Google MCP](https://antigravity.google/docs/mcp/) · [MCP stdio](https://modelcontextprotocol.io/specification/2025-11-25/basic/transports)

[Plan index](../README.md) · [Requirements](../docs/Coverage.md)
