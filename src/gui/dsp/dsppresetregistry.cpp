/*
 * Fooyin
 * Copyright © 2026, Luke Taylor <luket@pm.me>
 *
 * Fooyin is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * Fooyin is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with Fooyin.  If not, see <http://www.gnu.org/licenses/>.
 *
 */

#include "dsppresetregistry.h"
#include <utils/settings/settingsmanager.h>

#include <ranges>

using namespace Qt::StringLiterals;

namespace Fooyin {
DspPresetRegistry::DspPresetRegistry(SettingsManager* settings, QObject* parent)
    : ItemRegistry{u"DSP/ChainPresets"_s, settings, parent}
{
    QObject::connect(this, &RegistryBase::itemChanged, this, [this](int id) {
        if(const auto preset = itemById(id)) {
            Q_EMIT presetChanged(preset.value());
        }
    });

    loadItems();
    // Seed editable presets only once. Saving an empty list must keep it empty.
    if(!settings->fileContains(u"DSP/ChainPresets"_s)) {
        // The built-in FFmpeg resampler defaults to 48 kHz.
        const Engine::DspDefinition rate{u"fooyin.dsp.resampler"_s, u"Resampler (FFmpeg)"_s, true, true, 1, {}};
        const Engine::DspDefinition stereo{u"fooyin.dsp.downmixtostereo"_s, u"Downmix to stereo"_s, false, true, 2, {}};
        addItem({.name = tr("Resample to 48 kHz"), .chain = {{rate}, {}}});
        addItem({.name = tr("Multichannel to stereo"), .chain = {{stereo}, {}}});
    }
}

DspPresetRegistry::ItemList DspPresetRegistry::presetsByName() const
{
    auto presets = items();
    std::ranges::sort(presets, [](const auto& lhs, const auto& rhs) {
        const int comparison = QString::localeAwareCompare(lhs.name, rhs.name);
        return comparison != 0 ? comparison < 0 : lhs.id < rhs.id;
    });
    return presets;
}

void DspPresetRegistry::loadDefaults() { }
} // namespace Fooyin

#include "moc_dsppresetregistry.cpp"
