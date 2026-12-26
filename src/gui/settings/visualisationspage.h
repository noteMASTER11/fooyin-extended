// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

class QObject;
namespace Fooyin {
class EditableLayout;
class SettingsDialogController;
void registerVisualisationPages(EditableLayout* layout, SettingsDialogController* controller, QObject* parent);
} // namespace Fooyin
