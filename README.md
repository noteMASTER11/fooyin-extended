# fooyin Extended

A native Linux music player for people who want to see what they hear. Follow a track from start to finish in the full-track spectrogram, watch the live stereo spectrum and compare peak and VU levels without switching views.

[Releases](https://github.com/noteMASTER11/fooyin-extended/releases) · [Build from source](BUILD.md) · [v0.5 notes](docs/releases/v0.5.md) · [GPL-3.0-or-later](COPYING)

![Cockpit Turquoise playing a stereo frequency sweep, with a waveform seekbar, oscilloscope, spectrum, two spectrograms and level meters](docs/screenshots/turquoise.png)

## Start listening

1. Choose the [Linux package](docs/releases/v0.5.md#linux-packages) for your distribution and processor. The desktop entry is **fooyin Extended**. The command is `fooyin`.
2. Drop files onto the playlist. To index a music folder, press **Ctrl+P** and open **Media Library → Folders**.
3. Choose **Layout → Cockpit**, **Cockpit Ice** or **Cockpit Turquoise**. The amber layout opens on first launch. Each layout remembers its own colours and analysis settings.

The interface starts in English (UK). PipeWire is the preferred output. No DSP chain is active by default.

| Cockpit | Cockpit Ice |
| --- | --- |
| [![Amber meters and stereo spectrograms](docs/screenshots/cockpit.png)](docs/screenshots/cockpit.png) | [![Blue and cyan instruments](docs/screenshots/ice.png)](docs/screenshots/ice.png) |

The screenshots show real playback of diagnostic signals, including a frequency sweep and noise. The test tracks are not bundled.

## Preferences

Press **Ctrl+P** or choose **Edit → Settings**. The left pane selects a category. Use the tabs on the right or filter by a setting such as `FFT size`.

| Location | What you can change |
| --- | --- |
| **Display → Visualisations → Colours** | Edit the gradient for each instrument. The live and full-track spectrograms have independent colour maps. |
| **Display → Visualisations → Analysis** | Set FFT sizes, spectrum bands, peak markers and logarithmic frequency scales. |
| **Display → Visualisations → Meters & Waveforms** | Set peak hold, refresh rate, oscilloscope zoom and waveform options. |
| **Playback** | Choose the output, device, decoders, DSP chain, fading and queue behaviour. Expand **Playback → ReplayGain** for gain and scanner options. |
| **Media Library → Album List** | Edit grouping, display and sort scripts for the library tree. Right-click the tree and choose **Grouping** to switch views. |
| **Display → Artwork → Searching** | Set the order of front cover, back cover and artist image paths. |
| **Playlist** | Edit saving, columns and presets. |
| **Components** | Inspect native fooyin plugins. |

![Separate gradient swatches for each monitor in the active layout](docs/screenshots/colours.png)

| Output and buffering | Album List scripts |
| --- | --- |
| [![PipeWire device and 1000 ms buffer](docs/screenshots/output.png)](docs/screenshots/output.png) | [![Library grouping editor](docs/screenshots/album.png)](docs/screenshots/album.png) |

For detailed options, right-click an instrument and choose **Configure…**. Use **Layout → Export layout…** to back up a layout. File naming and encoding presets are in the track context menu under **File Operations** and **Convert**.

## Origins

[fooyin](https://github.com/fooyin/fooyin), created by Luke Taylor and contributors, is the upstream project and provides the playback engine, Qt interface, plugin API, library and visualisers. This fork started from [upstream commit 400c61b](https://github.com/fooyin/fooyin/commit/400c61be71eb1d80a7e4347bf954df38b568b679).

The Windows player [foobar2000](https://www.foobar2000.org/) and the [foobar2000 by Audiophile 2.0r2 collection](https://audiophilesoft.com/load/audiophilesoftware/foobar2000_by_audiophile/3-1-0-56) inspired the instrument layout, preferences and presets. The [porting notes](docs/releases/v0.5.md#settings-from-audiophile) describe the differences. The Linux build uses native fooyin components. It includes no Windows binaries or foobar2000 plugins and requires no Wine.

## Development

Work on `master`. Releases use two numeric components, starting with **v0.5**. See [Linux release builds](docs/RELEASING.md). Upstream [documentation](https://docs.fooyin.org/en/latest/) covers the player engine and scripting. Some settings have moved in this fork.
