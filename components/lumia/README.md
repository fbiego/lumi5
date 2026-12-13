# Lumia UI

Lumia is the **LVGL Pro** UI project for Lumi5 on the M5Stack Tab5. Open this folder
in LVGL Pro Editor to edit the interface and preview the portrait and landscape targets.

## What's inside

- `project.xml`: Display targets and the LVGL version to build against
- `globals.xml`: The place for project-wide constants, colors, fonts, styles, and subjects
- `screens/`, `components/`, `widgets/`: Your UI files, one per XML file. Each folder has a
  README describing what belongs in it
- `images/`, `fonts/`: Assets, converted and compiled in by the Editor
- `sim/`: The built-in simulator, see [`sim/README.md`](sim/README.md)

## Edit and preview

Open a screen under `screens/` in Design or XML mode. Select **Portrait** or **Landscape**
to preview how it fits the two display sizes. Use the hammer icon to export the C code and
compile the simulator. The ESP-IDF build uses the exported files when building Lumi5 for
the Tab5. [LVGL Pro Editor overview](https://lvgl.io/docs/pro/editor/overview) · [Firmware build guide](../../docs/firmware.md)

## Translations

[Lumia’s translation catalog](translations.xml) contains the tags and text for
English, German, Portuguese, Hungarian, French, and Spanish. Set
`translation_tag` on labels and `options_translation_tag` on dropdowns.
Components such as `wp_button` and `app_title` pass their `text` values to
their label’s translation tag. Keep dropdown entries in the same order across
languages when firmware uses the selected index.

Export the C code after editing the catalog or font ranges. On the Tab5, the
language picker is under **Settings → Time & Language**.

## Learn more

Check out the docs at **<https://lvgl.io/docs/pro>**. These are the key pages to learn XML:

- [XML overview](https://lvgl.io/docs/pro/syntax/overview): Basics of the syntax
- [Components](https://lvgl.io/docs/pro/syntax/components), [Widgets](https://lvgl.io/docs/pro/syntax/widgets) and [Screens](https://lvgl.io/docs/pro/syntax/screens): The basic building blocks of a UI
- [Built-in widgets](https://lvgl.io/docs/pro/built_in_widgets): the XML API of `lv_obj`, `lv_button`, `lv_slider`, etc, and all the style properties
- [Styles](https://lvgl.io/docs/pro/syntax/styles) and [Constants](https://lvgl.io/docs/pro/syntax/constants): To make UIs more maintainable
- [Data binding](https://lvgl.io/docs/pro/syntax/data-binding): Connect the UI to your application data
- [Testing](https://lvgl.io/docs/pro/syntax/testing) and the [CLI](https://lvgl.io/docs/pro/cli): To validate your work automatically
- [AI integration](https://lvgl.io/docs/pro/ai): For agents to learn how to work effectively with LVGL Pro and the XML

The [**lvgl/lvgl_pro**](https://github.com/lvgl/lvgl_pro) repository is also worth checking. It contains examples, tutorials, and
[`lvgl_widgets_xml/`](https://github.com/lvgl/lvgl_pro/tree/master/lvgl_widgets_xml) with the XML schema of LVGL's built-in widgets.
Both humans and agents can check exactly which properties, enums, styles, and other elements are available. See
[lv_slider.xml](https://github.com/lvgl/lvgl_pro/blob/master/lvgl_widgets_xml/v9.6.0/lv_slider.xml) as an example.
AI agents can clone the whole repo or get only one file.
