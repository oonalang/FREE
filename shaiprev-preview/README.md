# FREE native UI preview

This branch shares the original FREE login, menu shell, shell widgets and sidebar source between the original application and ShaiPrev. Import the branch ZIP, select `shaiprev-preview/shaiprev.json`, and build. A nonempty dummy value on the login preview opens a local menu scene. No license is issued, verified, forged or bypassed: the production callback still runs the original Login and success handling, and the preview never calls it. Do not enter real keys.

The standalone login key field is explicitly drawn inside the card rather than using the fork's split-column InputTextEx. Tap the field to open the original virtual keyboard; DONE closes it. The shell uses its original border, header, accent slider, sidebar navigation, icons and close button; each tab contains inert local widget fixtures, not the original feature controls. The preview does not compile game hooks or call game APIs. F50 and Font Awesome are embedded, while the secondary text font is the default ImGui font. Full visual fidelity and on-device validation remain outstanding.

The actual client currently targets ethnir.x10.mx. Run `bash shaiprev-preview/check-connections.sh` for a reachability-only diagnostic. Real signed authentication requires an authorized test key in the actual client.
