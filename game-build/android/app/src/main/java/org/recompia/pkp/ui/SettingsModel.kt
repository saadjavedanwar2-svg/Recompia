// SPDX-License-Identifier: GPL-3.0-or-later
package org.recompia.pkp.ui

import android.content.Context
import androidx.annotation.StringRes
import org.json.JSONObject
import org.recompia.pkp.Paths
import org.recompia.pkp.R
import org.recompia.pkp.hdrDisplayCapabilities
import org.recompia.pkp.reportedHdrPeak

/**
 * The short, phone-safe set of settings, grouped and labelled as in the PC launcher (launcher/src/settings-schema.js). Keys and
 * defaults come from the runtime's generated schemas (runtime/docs/controls_schema.json, pkp_ini_schema.json): a key the file
 * lacks reads as the game's own default, and nothing is written until the player changes it. Gameplay rows are every
 * `group: gameplay` key of the schema in its order (extras keep the schema's default, ON unless the row is opt_in).
 */
object SettingsModel {
    enum class File { PKP, CONTROLS }

    data class Option(val value: String, @StringRes val label: Int = 0, val text: String = "")

    sealed interface Row {
        val id: String
    }

    data class Toggle(override val id: String, val file: File, val section: String, val key: String, @StringRes val label: Int,
                      val def: Boolean, val parent: String? = null, @StringRes val note: Int = 0, val text: String = "") : Row

    data class Choice(override val id: String, val file: File, val section: String, val key: String, @StringRes val label: Int,
                      val def: String, val options: List<Option>, val parent: String? = null, val text: String = "",
                      @StringRes val note: Int = 0, val slider: Boolean = false) : Row

    data class Group(@StringRes val title: Int, val rows: List<Row>, @StringRes val note: Int = 0)

    // labels of the gameplay mods, from launcher/src/settings-schema.js GAMEPLAY; a key without one shows its name (never hidden)
    private val GAMEPLAY_LABELS = mapOf(
        "jump_momentum" to R.string.ui_mod_jump_momentum,
        "camera_aim" to R.string.ui_mod_camera_aim,
        "camera_aim_reach" to R.string.ui_mod_camera_aim_reach,
        "inventory_sort" to R.string.ui_mod_inventory_sort,
        "inventory_autosort" to R.string.ui_mod_inventory_autosort,
        "box_tabs" to R.string.ui_mod_box_tabs,
        "box_tab_pages" to R.string.ui_mod_box_tab_pages,
        "big_box_tabs" to R.string.ui_mod_big_box_tabs,
        "craft_search" to R.string.ui_mod_craft_search,
        "save_now" to R.string.ui_mod_save_now,
        "item_editor" to R.string.ui_mod_item_editor,
        "infinite_bag" to R.string.ui_mod_infinite_bag,
        "bag_max_stack" to R.string.ui_mod_bag_max_stack,
        "bag_all_slots" to R.string.ui_mod_bag_all_slots,
    )
    private val GAMEPLAY_NOTES = mapOf(
        "camera_aim" to R.string.ui_mod_camera_aim_note,
        "item_editor" to R.string.ui_mod_item_editor_note,
        "infinite_bag" to R.string.ui_mod_infinite_bag_note,
        "box_tabs" to R.string.ui_mod_big_box_tabs_note,
    )

    /** Game languages by the runtime's names (runtime/src/services/common.cpp kLangs); labels are the languages' own names. */
    private val LANGUAGES = listOf(
        "AmericanEnglish" to "English (US)", "BritishEnglish" to "English (UK)", "Japanese" to "日本語", "French" to "Français",
        "CanadianFrench" to "Français (Canada)", "German" to "Deutsch", "Italian" to "Italiano", "Spanish" to "Español (España)",
        "LatinAmericanSpanish" to "Español (Latinoamérica)", "Korean" to "한국어", "SimplifiedChinese" to "简体中文",
        "TraditionalChinese" to "繁體中文", "Dutch" to "Nederlands", "Russian" to "Русский", "Portuguese" to "Português",
        "BrazilianPortuguese" to "Português (Brasil)",
    )

    private class Schema(json: String) {
        val keys: List<JSONObject> = if (json.isBlank()) emptyList() else buildList {
            val sections = JSONObject(json).getJSONArray("sections")
            for (i in 0 until sections.length()) {
                val s = sections.getJSONObject(i)
                val ks = s.getJSONArray("keys")
                for (j in 0 until ks.length()) add(ks.getJSONObject(j).put("_section", s.getString("name")))
            }
        }
        fun key(section: String, key: String) = keys.firstOrNull { it.getString("_section") == section && it.getString("key") == key }
        fun def(section: String, key: String): String = key(section, key)?.optString("default") ?: ""
    }

    fun groups(ctx: Context): List<Group> {
        val controls = Schema(AppViewModel.readText(ctx, "controls_schema.json"))
        val pkp = Schema(AppViewModel.readText(ctx, "pkp_ini_schema.json"))
        val c = File.CONTROLS
        val display = Group(R.string.ui_set_display, listOf(
            // [pkp] resolution: the one resolution, percent of the screen per side, 15 to 100 in 5 % steps (more than 8 options: a stepper);
            // the game's Display tab moves the same key live. PhoneDefaults writes it (a value from older keys can sit between the steps).
            Choice(RESOLUTION, File.PKP, "pkp", "resolution", R.string.ui_set_render_scale, "100", (15..100 step 5).map { Option("$it", text = "$it%") },
                note = R.string.ui_set_render_note),
            // [display] dynamic_resolution: off by default (it overrides the player's resolution); capped by the row above
            Toggle("dynamic_resolution", c, "display", "dynamic_resolution", R.string.ui_set_dynres, false, note = R.string.ui_set_dynres_note),
            Choice("fps_limit", c, "display", "fps_limit", R.string.ui_set_fps_limit, controls.def("display", "fps_limit"), fpsOptions(ctx),
                note = R.string.ui_set_fps_limit_note),
            // [gfx] shadow_map_scale (runtime 0.25..1, default 1 = the game's 2048 map, read once at the first shadow map)
            Choice("shadow_map_scale", File.PKP, "gfx", "shadow_map_scale", R.string.ui_set_shadow, "1", listOf(
                Option("1", R.string.ui_set_shadow_high), Option("0.75", R.string.ui_set_shadow_medium), Option("0.5", R.string.ui_set_shadow_low)),
                note = R.string.ui_set_shadow_note),
            Toggle("fps_show", c, "fps", "show", R.string.ui_set_fps_show, truthy(controls.def("fps", "show"))),
            // [fps] detail: Full (2) also shows heat and load on a phone (the separate [fps] thermal key is retired)
            Choice("fps_detail", c, "fps", "detail", R.string.ui_set_fps_detail, controls.def("fps", "detail").ifEmpty { "1" }, listOf(
                Option("0", R.string.ui_set_fps_detail_0), Option("1", R.string.ui_set_fps_detail_1), Option("2", R.string.ui_set_fps_detail_2))),
            // the phone's one Upscaler row (runtime pkp_options_rows phone_upscaler_get/set): Off / SGSR = pkp.ini [pkp] scene_upscaler 0/1,
            // SGSR 2 = controls.ini [upscale] mode sgsr2 (readOne / write keep the two keys exclusive, as the in-game row does)
            // SGSR 2 is not offered on the low-memory profile (lowMemoryProfile; the runtime runs a stored sgsr2 as SGSR there)
            Choice(PHONE_UPSCALER, File.PKP, "pkp", "scene_upscaler", R.string.ui_set_upscale, "1", listOf(
                Option("0", R.string.ui_set_upscale_off), Option("1", text = "SGSR")) + if (lowMemoryProfile()) emptyList() else listOf(Option("2", text = "SGSR 2")),
                note = R.string.ui_set_upscale_note),
        ), note = R.string.ui_set_display_note)
        val hdr = hdrDisplayCapabilities(ctx.display)?.let { caps ->
            val reportedPeak = reportedHdrPeak(caps)
            val peak = reportedPeak ?: 1000
            // Mirrors hdr_auto_peak_nits and hdr_peak_limit_nits in the runtime.
            val peakLimit = 4000
            val autoPeak = ctx.getString(
                if (reportedPeak != null) R.string.ui_set_hdr_auto_peak else R.string.ui_set_hdr_fallback_peak, (peak * 2).coerceAtMost(peakLimit)
            )
            val peaks = 200..peakLimit step 50
            listOf(Group(R.string.ui_set_hdr, listOf(
                Choice("hdr_mode", c, "hdr", "mode", R.string.ui_set_hdr_mode, "auto", listOf(
                    Option("off", R.string.ui_off), Option("auto", R.string.ui_set_automatic),
                    Option("on", R.string.ui_set_hdr_on), Option("native", R.string.ui_set_hdr_native))),
                Choice("hdr_format", c, "hdr", "format", R.string.ui_set_hdr_format, controls.def("hdr", "format"), listOf(
                    Option("auto", R.string.ui_set_automatic), Option("hdr10", text = "HDR10"), Option("scrgb", text = "scRGB"))),
                Choice("hdr_peak", c, "hdr", "peak_nits", R.string.ui_set_hdr_peak, controls.def("hdr", "peak_nits"),
                    listOf(Option("0", text = autoPeak)) + peaks.map { Option("$it", text = "$it nits") }, slider = true),
                Choice("hdr_white", c, "hdr", "paper_white_nits", R.string.ui_set_hdr_white, controls.def("hdr", "paper_white_nits"),
                    listOf(Option("0", R.string.ui_set_automatic)) + (80..500 step 10).map { Option("$it", text = "$it nits") }, slider = true),
                Choice("hdr_boost", c, "hdr", "highlight_boost", R.string.ui_set_hdr_boost, controls.def("hdr", "highlight_boost"),
                    (0..200 step 5).map { val n = it.toBigDecimal().movePointLeft(2); Option(n.stripTrailingZeros().toPlainString(), text = n.toPlainString()) }, slider = true),
            ), note = R.string.ui_set_hdr_note))
        }.orEmpty()
        val game = Group(R.string.ui_set_game, listOf(
            Choice("language", c, "tweaks", "language", R.string.ui_set_language, controls.def("tweaks", "language"),
                listOf(Option("auto", R.string.ui_set_automatic)) + LANGUAGES.map { Option(it.first, text = it.second) }),
            // the game's rumble, on a pad with motors or else the phone's own vibrator; the in-game row is Controls > Rumble Strength
            Choice("rumble_scale", c, "pad", "rumble_scale", R.string.ui_set_vibration, controls.def("pad", "rumble_scale"),
                (0..200 step 10).map { val n = it.toBigDecimal().movePointLeft(2).stripTrailingZeros().toPlainString()
                    if (it == 0) Option("0", R.string.ui_off) else Option(n, text = "$it%") }, slider = true),
        ))
        val rows = pkp.keys.filter { it.getString("_section") == "pkp" && it.optString("group") == "gameplay" && !it.optBoolean("hidden") }
        val gameplay = Group(R.string.ui_set_gameplay, rows.map { k ->
            val key = k.getString("key")
            val label = GAMEPLAY_LABELS[key] ?: 0
            val parent = k.optString("parent").ifEmpty { null }
            if (k.optString("type") == "bool") Toggle(key, File.PKP, "pkp", key, label, truthy(k.optString("default")), parent, GAMEPLAY_NOTES[key] ?: 0, key)
            else {
                val min = k.optInt("min", 0); val max = k.optInt("max", min)
                Choice(key, File.PKP, "pkp", key, label, k.optString("default"),
                    (min..max).map { n -> if (n == 0 && key == "camera_aim_reach") Option("0", R.string.ui_off) else Option(n.toString(), text = n.toString()) },
                    parent, key)
            }
        }.sortedForParents(), note = R.string.ui_set_gameplay_note)
        return listOf(display, game) + hdr + gameplay
    }

    /** Each mod's settings directly under its switch, in schema order (launcher gameplayRows). */
    private fun List<Row>.sortedForParents(): List<Row> {
        val parentOf = { r: Row -> (r as? Toggle)?.parent ?: (r as? Choice)?.parent }
        return filter { parentOf(it) == null }.flatMap { sw -> listOf(sw) + filter { parentOf(it) == sw.id } }
    }

    fun truthy(v: String?) = v?.trim()?.lowercase() in setOf("1", "true", "yes", "on")

    // The runtime's rule (frame_limiter.h shows_evenly, kRefreshTolerance, kMinFrameLimit, even_frame_limits), kept identical with the
    // same test vectors (selfCheck here, static_assert there): fps is shown evenly at a rate when it is rate / k for a whole k, within
    // 0.5 %; the lists start at 20 fps, where the game still keeps real speed
    private const val REFRESH_TOLERANCE = 0.005
    private const val MIN_FRAME_LIMIT = 20
    private fun showsEvenly(rate: Double, fps: Double): Boolean {
        val k = (rate / fps + 0.5).toLong()
        return k >= 1 && kotlin.math.abs(rate / k - fps) <= fps * REFRESH_TOLERANCE
    }
    /** Every whole fps from 20 that one of these refresh rates (ascending) shows evenly (60 / 120 Hz: 20 24 30 40 60 120); on an adaptive
     *  refresh display ([arr]) every 5 fps from 20 to 60, then its modes above 60. */
    fun evenFrameLimits(modes: List<Float>, arr: Boolean = false): List<Int> {
        val rates = modes.sorted().fold(listOf<Float>()) { l, r -> if (l.any { kotlin.math.abs(it - r) < 0.5f }) l else l + r }   // as the runtime
        val top = rates.lastOrNull() ?: return emptyList()
        if (arr) return (MIN_FRAME_LIMIT..60 step 5).toList() + rates.filter { it > 60.5f }.map { (it + 0.5f).toInt() }
        return (MIN_FRAME_LIMIT..top.toInt() + 1).filter { f -> rates.any { showsEvenly(it.toDouble(), f.toDouble()) } }
    }

    /** fps_limit options: Match display, the panel's even limits (its current rate's when its modes are unknown), Unlimited; a saved
     *  limit outside them stays as the current choice, marked uneven (the ini is never rewritten). */
    private fun fpsOptions(ctx: Context): List<Option> {
        val display = ctx.getSystemService(android.hardware.display.DisplayManager::class.java)?.getDisplay(android.view.Display.DEFAULT_DISPLAY)
        val arr = DeviceFacts.adaptiveRefresh(display)
        val even = evenFrameLimits(DeviceFacts.refreshRates(ctx, display).ifEmpty { listOfNotNull(display?.refreshRate) }, arr)
        val saved = Ini.load(fileOf(File.CONTROLS)).get("display", "fps_limit")?.trim()?.toIntOrNull()?.takeIf { it > 0 && it !in even }
        val limits = (even + listOfNotNull(saved)).sorted().map {   // nothing is uneven on an adaptive refresh display
            if (it == saved && !arr) Option("$it", text = ctx.getString(R.string.ui_set_fps_uneven, it)) else Option("$it", text = "$it")
        }
        return listOf(Option("auto", R.string.ui_set_match_display)) + limits + Option("0", R.string.ui_set_unlimited)
    }

    fun selfCheck() {
        // the test vectors of frame_limiter.cpp's static_asserts, kept identical
        check(evenFrameLimits(listOf(60f)) == listOf(20, 30, 60))
        check(evenFrameLimits(listOf(59.94f)) == listOf(20, 30, 60))
        check(evenFrameLimits(listOf(60f, 90f)) == listOf(20, 30, 45, 60, 90))
        check(evenFrameLimits(listOf(60f, 120f)) == listOf(20, 24, 30, 40, 60, 120))
        check(evenFrameLimits(listOf(60f, 90f, 120f)) == listOf(20, 24, 30, 40, 45, 60, 90, 120))
        check(evenFrameLimits(emptyList()).isEmpty())
        check(evenFrameLimits(listOf(60f, 120f), arr = true) == listOf(20, 25, 30, 35, 40, 45, 50, 55, 60, 120))
        // a foldable's real mode set (its 10 Hz mode is below every limit)
        check(evenFrameLimits(listOf(10f, 24.000002f, 30.000002f, 48.000004f, 60.000004f, 80f, 96.00001f, 120.00001f)) ==
            listOf(20, 24, 30, 32, 40, 48, 60, 80, 96, 120))
    }

    private fun fileOf(f: File) = if (f == File.PKP) Paths.pkpIni else Paths.controlsIni

    /** The low-memory profile (PhoneDefaults writes [gfx] present_scale below 100 there, the runtime's own test): no SGSR 2. */
    private fun lowMemoryProfile(pkp: Ini = Ini.load(fileOf(File.PKP))) = (pkp.get("gfx", "present_scale")?.trim()?.toIntOrNull() ?: 100) < 100

    const val PHONE_UPSCALER = "phone_upscaler"
    const val RESOLUTION = "resolution"

    /** Current values by row id: the file's value, else the schema default. */
    fun read(groups: List<Group>): Map<String, String> {
        val inis = File.entries.associateWith { Ini.load(fileOf(it)) }
        return groups.flatMap { it.rows }.associate { readOne(it, inis) }
    }

    private fun readOne(r: Row, inis: Map<File, Ini>): Pair<String, String> =
            if (r.id == PHONE_UPSCALER && !lowMemoryProfile(inis[File.PKP]!!) && inis[File.CONTROLS]!!.get("upscale", "mode")?.trim()?.lowercase() == "sgsr2") r.id to "2"
            else when (r) {
                is Toggle -> r.id to (inis[r.file]!!.get(r.section, r.key)?.let { if (truthy(it)) "1" else "0" } ?: if (r.def) "1" else "0")
                is Choice -> {
                    val value = inis[r.file]!!.get(r.section, r.key)?.ifBlank { null } ?: r.def
                    r.id to if (r.section == "hdr") value.toBigDecimalOrNull()?.stripTrailingZeros()?.toPlainString() ?: value else value
                }
            }

    fun write(row: Row, value: String) {
        if (row.id == PHONE_UPSCALER) {   // SGSR 2 is the temporal mode in controls.ini; SGSR / Off are the game ini's key
            val controls = Ini.load(fileOf(File.CONTROLS))
            val sgsr2 = controls.get("upscale", "mode")?.trim()?.lowercase() == "sgsr2"
            if (value == "2" || sgsr2) {
                controls.set("upscale", "mode", if (value == "2") "sgsr2" else "off")
                controls.save(fileOf(File.CONTROLS))
            }
            val pkp = Ini.load(fileOf(File.PKP))
            pkp.set("pkp", "scene_upscaler", if (value == "1") "1" else "0")
            pkp.save(fileOf(File.PKP))
            return
        }
        val (file, section, key) = when (row) {
            is Toggle -> Triple(row.file, row.section, row.key)
            is Choice -> Triple(row.file, row.section, row.key)
        }
        val ini = Ini.load(fileOf(file))
        ini.set(section, key, value)
        ini.save(fileOf(file))
    }

}
