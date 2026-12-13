# Security and dependency checks

Run date: 2026-12-13.

- `gitleaks dir --no-banner --redact --exit-code 1 .`: pass, no leaks found.
- `trivy fs --scanners vuln,secret,misconfig --quiet .`: pass, no vulnerabilities, secrets, or misconfigurations detected; the repository has no third-party runtime dependency manifest.
- Manual static review: no raw C string APIs, shell execution, network code, credentials, or deserialization are present in the engine.

Semgrep was attempted but the installed macOS package could not create its user log under the host’s restricted global path. It is not used as a project gate because the repository has no dependency or network surface that it can materially extend here; CI retains least-privilege checkout/test/secret scanning and the manual review is recorded explicitly.

