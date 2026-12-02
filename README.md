# Burrow

Burrow is a client mod for Discord on iOS. It's built on [Kettu](https://codeberg.org/cocobo1/Kettu) and [KettuTweak](https://github.com/C0C0B01/KettuTweak), the maintained continuation of [Bunny](https://github.com/bunny-mod/Bunny) (archived May 2025). That means it includes the fixes for newer Discord versions that Bunny never got. Everything is BSD-3-Clause; see `LICENSE` and `js/LICENSE`.

## Layout

- `js/` contains the mod itself: the JavaScript bundle that runs inside Discord (settings, plugins, themes).
- `Sources/`, `Headers/`, `Makefile` and `control` make up the iOS tweak that loads the bundle into Discord.
- `assets/burrow-icon.png` is the app icon used in the IPA.

## Builds (GitHub Actions)

- **Build JS bundle** runs on every push that touches `js/`. It publishes `burrow.min.js` to the `builds` branch, and the app loads it from
  `https://raw.githubusercontent.com/really-gavin/burrow/builds/burrow.min.js`. Because of this, changes to the mod reach installed copies without a new IPA.
- **Deploy Build** is started by hand from the Actions tab. It builds the tweak and patches it into a Discord IPA, and it needs a direct download link to a **decrypted** Discord IPA. Tick "Release" to publish `Burrow.ipa` as a GitHub release. Otherwise you can download the IPA from the run's artifacts.

To install the IPA, use a sideloading tool such as AltStore, SideStore or Sideloadly. `app-repo.json` is an AltStore/SideStore source that gets updated with each release.

## Credits

Burrow is based on work by cocobo1, Bwlok and the Kettu contributors, the Bunny/Pyoncord team, and Team Vendetta.
