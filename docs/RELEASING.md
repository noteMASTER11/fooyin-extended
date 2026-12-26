# Linux releases

Use a two-component version such as `0.5`. The matching Git tag is `v0.5`.

1. Update `VERSION` in the root CMake project, `pkgver` in `dist/linux/arch/PKGBUILD`, AppStream metadata, release notes and README screenshots.
2. Build and test the checkout. Review the Linux package matrix and update `ci/check-release.sh` together. Push the reviewed commit to `master`.
3. Run **Linux packages** manually on `master` for a test build. The manual build uploads workflow artifacts only.
4. Run **Release from master** or push the matching tag for a release. The workflow validates the version, builds the Linux packages, checks the complete artifact set, generates SHA256SUMS and publishes the release using GitHub's workflow token.

Use a new version for fixes to a published release. Keep existing tags intact. The two-component release version is independent of the upstream fooyin ABI.

The Arch job packages a git archive with makepkg. Debian and Ubuntu use CPack DEB, Fedora uses CPack RPM and Flatpak uses the local source tree. The AppImage job builds a deployed AppDir on each target architecture and reuses it for the self-extracting launcher. Run the launcher with `--check` to verify its embedded payload.
