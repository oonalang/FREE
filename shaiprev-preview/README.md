# FREE native login preview

This branch uses the original FREE authentication panel drawing instructions in a shared file, `src/main/jni/System/UI/FreeLoginPresentation.inl`, included by both the original Main.cpp and the ShaiPrev adapter. The original branch is untouched. No game hooks, memory readers, or game libraries are included in the preview target.

Import this branch into ShaiPrev, rescan, and choose `shaiprev-preview/shaiprev.json`. Build the target. Edit the shared presentation file for live changes. The embedded F50 font and bundled ImGui are used; the standalone key field uses ImGui InputText and the original virtual keyboard. The secondary font falls back to ImGui's default. Visual fidelity and Android runtime behavior still require device validation.

The preview is offline: authenticate reports that live authentication requires the Android client, and portal buttons use their existing fallback messages. It does not issue, consume, reset or validate real licenses. The cached-key and clipboard behavior is limited to the preview process. The rest of the original menu is not adapted by this target.

The actual client currently targets ethnir.x10.mx in Includes/Jni_Stuff.h. For a non-mutating endpoint reachability check on Termux, run `bash shaiprev-preview/check-connections.sh` from the repo root. This checks HTTPS and HTTP response status only. A successful TLS handshake or HTTP response is not evidence of successful signed protocol-v2 authentication. Test that separately using an authorized test key in the actual client; do not enter production keys into the offline preview.
