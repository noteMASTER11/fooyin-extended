// SPDX-License-Identifier: GPL-3.0-or-later
#include "visualisationspage.h"

#include <gui/layout/editablelayout.h>
#include <gui/widgets/brushsourcebutton.h>
#include <utils/settings/settingspage.h>

#include <QCheckBox>
#include <QComboBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QJsonObject>
#include <QLabel>
#include <QPointer>
#include <QSpinBox>

using namespace Qt::StringLiterals;

namespace Fooyin {
namespace {
enum class Tab
{
    Colours,
    Analysis,
    Meters
};

// Each editor keeps a patch for one instance. Merge just the changed fields at
// Apply so a separate Configure dialog can change unrelated options safely.
class Instrument : public QGroupBox
{
public:
    Instrument(FyWidget* widget, const QJsonObject& config, const QString& title, QWidget* parent)
        : QGroupBox(title, parent)
        , m_widget(widget)
        , m_data(config)
        , m_form(new QFormLayout(this))
    {
        m_form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
        m_form->setLabelAlignment(Qt::AlignLeft);
    }

    void brush(const QString& label, const QString& key)
    {
        auto* button = new BrushSourceButton(this, true);
        button->setSwatchOnly(true);
        button->setMinimumWidth(180);
        button->setAccessibleName(label);
        const auto source = readOptionalBrushSource(m_data.value(key)).value_or(QPalette::Highlight);
        button->setValue(source, palette(), QPalette::Active);
        m_form->addRow(label, button);
        connect(button, &BrushSourceButton::editingFinished, this, [this, button, key](bool accepted) {
            if(accepted) {
                m_changes[key] = brushSourceToJson(button->value());
                if(m_data.contains("UseCustomColours"_L1)) {
                    m_changes["UseCustomColours"_L1] = true;
                }
            }
        });
    }

    void toggle(const QString& label, const QString& key)
    {
        auto* check = new QCheckBox(label, this);
        check->setChecked(m_data.value(key).toBool());
        m_form->addRow(check);
        connect(check, &QCheckBox::toggled, this, [this, key](bool value) { m_changes[key] = value; });
    }

    void number(const QString& label, const QString& key, int low, int high, const QString& suffix = {})
    {
        auto* spin = new QSpinBox(this);
        spin->setRange(low, high);
        spin->setSuffix(suffix);
        spin->setValue(m_data.value(key).toInt());
        m_form->addRow(label, spin);
        connect(spin, &QSpinBox::valueChanged, this, [this, key](int value) { m_changes[key] = value; });
    }

    void fft()
    {
        auto* combo     = new QComboBox(this);
        const auto mode = m_data.value("FftSizingMode"_L1);
        if(!mode.isUndefined()) {
            combo->addItem(tr("Use window duration"), 0);
        }
        for(const int size : {256, 512, 1024, 2048, 4096, 8192, 16384}) {
            combo->addItem(QString::number(size), size);
        }
        combo->setCurrentIndex(combo->findData(mode.toInt() == 1 ? 0 : m_data.value("FftSize"_L1).toInt()));
        m_form->addRow(tr("FFT size"), combo);
        connect(combo, &QComboBox::currentIndexChanged, this, [this, combo, mode](int) {
            const int size = combo->currentData().toInt();
            if(size)
                m_changes["FftSize"_L1] = size;
            if(!mode.isUndefined())
                m_changes["FftSizingMode"_L1] = size ? 0 : 1;
        });
    }

    void apply()
    {
        if(!m_widget || m_changes.isEmpty())
            return;
        QJsonObject current;
        m_widget->saveLayoutData(current);
        for(auto it = m_changes.constBegin(); it != m_changes.constEnd(); ++it) {
            current.insert(it.key(), it.value());
        }
        m_widget->loadLayoutData(current);
        m_changes = {};
    }

private:
    QPointer<FyWidget> m_widget;
    QJsonObject m_data;
    QJsonObject m_changes;
    QFormLayout* m_form;
};

class VisualisationEditor : public SettingsPageWidget
{
public:
    VisualisationEditor(EditableLayout* layout, Tab tab)
        : m_layout(layout)
        , m_tab(tab)
        , m_grid(new QGridLayout(this))
    {
        connect(layout, &EditableLayout::layoutChanged, this, &VisualisationEditor::load, Qt::QueuedConnection);
        connect(layout, &EditableLayout::widgetsChanged, this, &VisualisationEditor::load, Qt::QueuedConnection);
    }

    void load() override
    {
        m_editors.clear();
        while(auto* item = m_grid->takeAt(0)) {
            delete item->widget();
            delete item;
        }
        const QStringList analysers{u"Spectrum"_s, u"Spectrogram"_s};
        const QStringList meters{u"VUMeter"_s, u"PeakMeter"_s, u"Oscilloscope"_s, u"WaveBar"_s};
        const auto types   = m_tab == Tab::Analysis ? analysers : (m_tab == Tab::Meters ? meters : analysers + meters);
        const auto widgets = m_layout->allWidgets();
        int row            = 0;
        for(const auto& type : types) {
            for(auto* widget : widgets) {
                if(widget->layoutName() != type)
                    continue;
                QJsonObject config;
                widget->saveLayoutData(config);
                const bool spectrogram = type == "Spectrogram"_L1;
                const bool fullTrack   = config.value("PresentationMode"_L1).toInt() == 2;
                QString title          = widget->name();
                if(spectrogram)
                    title += fullTrack ? tr(" · Full track") : tr(" · Live");
                auto* group = new Instrument(widget, config, title, this);
                m_grid->addWidget(group, row / 2, row % 2, Qt::AlignTop);
                ++row;
                m_editors.push_back(group);
                if(m_tab == Tab::Colours) {
                    if(spectrogram)
                        group->brush(tr("Intensity"), u"Gradient"_s);
                    else if(type == "WaveBar"_L1) {
                        group->brush(tr("Upper · played"), u"MaxPlayedColour"_s);
                        group->brush(tr("Lower · played"), u"MinPlayedColour"_s);
                        group->brush(tr("Upper · remaining"), u"MaxUnplayedColour"_s);
                        group->brush(tr("Lower · remaining"), u"MinUnplayedColour"_s);
                    }
                    else if(type == "Oscilloscope"_L1)
                        group->brush(tr("Trace"), u"WaveformColour"_s);
                    else
                        group->brush(tr("Bars"), u"BarGradient"_s);
                }
                else if(m_tab == Tab::Analysis) {
                    group->fft();
                    if(spectrogram) {
                        group->number(tr("Minimum level"), u"MinDb"_s, -120, 0, u" dB"_s);
                        group->toggle(tr("Logarithmic frequencies"), u"LogFrequency"_s);
                        group->toggle(tr("Frequency labels"), u"ShowLeftLabels"_s);
                        if(fullTrack)
                            group->toggle(tr("Show cursor"), u"ShowCursor"_s);
                    }
                    else {
                        group->number(tr("Bands"), u"BandCount"_s, 1, 2048);
                        group->number(tr("Refresh rate"), u"UpdateFps"_s, 15, 240, u" fps"_s);
                        group->toggle(tr("Show peaks"), u"PeaksEnabled"_s);
                    }
                }
                else if(type == "Oscilloscope"_L1) {
                    group->number(tr("Time span"), u"CurveDurationMs"_s, 25, 1000, u" ms"_s);
                    group->number(tr("Zoom"), u"ZoomPercent"_s, 50, 800, u" %"_s);
                    group->number(tr("Refresh rate"), u"UpdateFps"_s, 15, 240, u" fps"_s);
                    group->toggle(tr("Zero line"), u"ShowZeroLine"_s);
                }
                else if(type == "WaveBar"_L1) {
                    group->toggle(tr("Normalise to peak"), u"NormaliseToPeak"_s);
                    group->toggle(tr("Decibel scale"), u"DecibelScale"_s);
                    group->toggle(tr("Show cursor"), u"ShowCursor"_s);
                    group->toggle(tr("Show labels"), u"ShowLabels"_s);
                }
                else {
                    group->number(tr("Peak hold"), u"PeakHoldTimeMs"_s, 0, 5000, u" ms"_s);
                    group->number(tr("Refresh rate"), u"UpdateFps"_s, 15, 240, u" fps"_s);
                    group->toggle(tr("Show peaks"), u"ShowPeaks"_s);
                    group->toggle(tr("Clear when paused"), u"ClearWhenPaused"_s);
                }
            }
        }
        auto* hint = new QLabel(row == 0 ? tr("This layout has no matching visualisations.")
                                         : tr("These settings apply to the current layout. Right-click a visualisation "
                                              "and choose Configure… for more options."),
                                this);
        hint->setWordWrap(true);
        m_grid->addWidget(hint, (row + 1) / 2, 0, 1, 2, Qt::AlignTop);
        m_grid->setColumnStretch(0, 1);
        m_grid->setColumnStretch(1, 1);
        m_grid->setAlignment(Qt::AlignTop);
    }

    void apply() override
    {
        for(auto* editor : m_editors)
            editor->apply();
    }

    // SettingsDialog calls load() after reset. Revert to the active layout's
    // saved values without removing its custom palette or changing other tabs.
    void reset() override { }

private:
    EditableLayout* m_layout;
    Tab m_tab;
    QGridLayout* m_grid;
    std::vector<Instrument*> m_editors;
};

class VisualisationPage : public SettingsPage
{
public:
    VisualisationPage(EditableLayout* layout, SettingsDialogController* controller, QObject* parent, Tab tab,
                      const char* pageId, const QString& title, const QStringList& keywords)
        : SettingsPage(controller, parent)
    {
        setId(pageId);
        setCategory({tr("Display"), tr("Visualisations")});
        setName(title);
        setSearchKeywords(keywords);
        setWidgetCreator([layout, tab] { return new VisualisationEditor(layout, tab); });
    }
};
} // namespace

void registerVisualisationPages(EditableLayout* layout, SettingsDialogController* controller, QObject* parent)
{
    using P = VisualisationPage;
    new P(layout, controller, parent, Tab::Colours, "Fooyin.Page.Interface.Visualisations.Colours", P::tr("Colours"),
          {P::tr("Gradient"), P::tr("Spectrum"), P::tr("Spectrogram"), P::tr("Waveform"), P::tr("Oscilloscope"),
           P::tr("Meters")});
    new P(layout, controller, parent, Tab::Analysis, "Fooyin.Page.Interface.Visualisations.Analysis", P::tr("Analysis"),
          {P::tr("FFT size"), P::tr("Spectrum"), P::tr("Spectrogram"), P::tr("Bands"), P::tr("Frequencies"),
           P::tr("Refresh rate")});
    new P(layout, controller, parent, Tab::Meters, "Fooyin.Page.Interface.Visualisations.Meters",
          P::tr("Meters && Waveforms"),
          {P::tr("VU meter"), P::tr("Peak hold"), P::tr("Oscilloscope"), P::tr("WaveBar"), P::tr("Zoom"),
           P::tr("Refresh rate")});
}
} // namespace Fooyin
