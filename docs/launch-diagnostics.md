# Launch diagnostics

Each launch that reaches the overlay bootstrap writes Documents/рро/launch-PID.log.
The journal records bootstrap, runtime probes, hook source lines/results and the first overlay frame.
Fatal POSIX signals append their signal number and fault address on a best-effort basis.
SIGKILL, termination before the bootstrap, storage failures and handlers replaced by other libraries cannot be captured reliably.

To expose Documents in the iOS Files app, merge both keys from Files-access.plist into the HOST APP Info.plist before signing the IPA.
Do not replace the entire host Info.plist with this fragment. A dylib cannot enable Springboard file sharing by itself.
No account identifiers, passwords, tokens or response payloads are written to this journal.
