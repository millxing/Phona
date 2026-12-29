// Headless tests of the menu settings as hidden parameters (src/McpMenu.hpp): a program that
// controls Rack (RackMCP) sets the right-click menu settings of Phona, Phona Script and Phona Lab
// through parameters. The panel parameters keep their numbers, and the saved patch does not change.
#include "../src/Phona.cpp"
#include <iostream>
Plugin* pluginInstance = nullptr;
Model* modelPhonaLab = nullptr;
Model* modelPhonaView = nullptr;
Model* modelPhonaScope = nullptr;
Model* modelPhonaScript = nullptr;

static int failures = 0;
#define CHECK(condition) \
	do { \
		if (!(condition)) { \
			std::printf("FAIL line %d: %s\n", __LINE__, #condition); \
			failures++; \
		} \
	} while (0)

static std::string dump(json_t* j) {
	char* s = json_dumps(j, JSON_SORT_KEYS);
	std::string out = s ? s : "";
	std::free(s);
	return out;
}

// What RackMCP does for set_parameter with "display": the text, then the number that the
// quantity has after it. Returns the number before (RackMCP keeps it for Undo).
static float setDisplay(Module& m, int param, const std::string& text) {
	ParamQuantity* q = m.paramQuantities[param];
	float before = m.params[param].getValue();
	q->setDisplayValueString(text);
	m.params[param].setValue(m.params[param].getValue());
	return before;
}

int main() {
	Context context;
	context.engine = new engine::Engine;
	contextSet(&context);
	Plugin plugin;
	plugin.slug = "Spunoza";
	plugin.version = "2.0.0";
	// Module::fromJson looks for the model in the list of plugins.
	plugin.addModel(modelPhona);
	plugin::plugins.push_back(&plugin);

	// --- Phona ---
	{
		Phona m;
		m.model = modelPhona;
		// The panel parameters keep their numbers. Six menu parameters come after them.
		CHECK(Phona::PARAMS_LEN == 29 && Phona::SOURCE_ATT_PARAM == 28);
		CHECK((int) m.params.size() == Phona::ALL_PARAMS_LEN && Phona::ALL_PARAMS_LEN == 37);
		CHECK(m.paramQuantities[0]->name == "Pitch" && m.paramQuantities[28]->name == "Source CV amount");
		CHECK(m.paramQuantities[Phona::MENU_VOICES_PARAM]->name == "Menu: Polyphony (max voices)" && Phona::MENU_VOICES_PARAM == 29);
		CHECK(m.paramQuantities[Phona::MENU_QUALITY_PARAM]->name == "Menu: Quality" && Phona::MENU_QUALITY_PARAM == 30);
		CHECK(m.paramQuantities[Phona::MENU_MODE_PARAM]->name == "Menu: Text mode" && Phona::MENU_MODE_PARAM == 31);
		CHECK(m.paramQuantities[Phona::MENU_TEXT_PARAM]->name == "Menu: Text (lyrics, or a beatbox pattern)" && Phona::MENU_TEXT_PARAM == 32);
		CHECK(m.paramQuantities[Phona::MENU_CLEAR_PARAM]->name == "Action: Clear text" && Phona::MENU_CLEAR_PARAM == 33);
		CHECK(m.paramQuantities[Phona::MENU_TIMING_PARAM]->name == "Menu: Lyric timing" && Phona::MENU_TIMING_PARAM == 34);
		// The defaults: 1 voice, Eco, Lyrics, no text.
		Param& voices = m.params[Phona::MENU_VOICES_PARAM];
		Param& quality = m.params[Phona::MENU_QUALITY_PARAM];
		Param& mode = m.params[Phona::MENU_MODE_PARAM];
		Param& text = m.params[Phona::MENU_TEXT_PARAM];
		Param& clear = m.params[Phona::MENU_CLEAR_PARAM];
		m.stepMenus(nullptr);
		CHECK(voices.getValue() == 1.f && quality.getValue() == 0.f && mode.getValue() == 0.f && text.getValue() == 0.f && clear.getValue() == 0.f);
		CHECK(m.paramQuantities[Phona::MENU_VOICES_PARAM]->minValue == 1.f && m.paramQuantities[Phona::MENU_VOICES_PARAM]->maxValue == 4.f);
		CHECK(m.paramQuantities[Phona::MENU_QUALITY_PARAM]->getDisplayValueString() == "Eco");
		CHECK(m.paramQuantities[Phona::MENU_MODE_PARAM]->getDisplayValueString() == "Lyrics");
		CHECK(m.paramQuantities[Phona::MENU_TIMING_PARAM]->getDisplayValueString() == "Classic");
		for (int i = Phona::PARAMS_LEN; i < Phona::ALL_PARAMS_LEN; i++)
			CHECK(!m.paramQuantities[i]->randomizeEnabled);

		// A parameter sets its setting.
		voices.setValue(3.f);
		quality.setValue(1.f);
		mode.setValue(1.f);
		m.stepMenus(nullptr);
		CHECK(m.polyMax.load() == 3 && !m.eco.load() && m.beatMode.load());
		CHECK(m.paramQuantities[Phona::MENU_QUALITY_PARAM]->getDisplayValueString() == "Full (more CPU)");
		CHECK(m.paramQuantities[Phona::MENU_MODE_PARAM]->getDisplayValueString() == "Beatbox");
		// The menu sets the setting: the parameter follows.
		m.setPolyMax(2);
		m.eco = true;
		m.setBeatMode(false);
		m.stepMenus(nullptr);
		CHECK(voices.getValue() == 2.f && quality.getValue() == 0.f && mode.getValue() == 0.f);
		CHECK(m.polyMax.load() == 2 && m.eco.load() && !m.beatMode.load());
		// A value out of the range goes to the nearest good value. A value between two numbers is rounded.
		voices.setValue(9.f);
		m.stepMenus(nullptr);
		CHECK(m.polyMax.load() == 4 && voices.getValue() == 4.f);
		voices.setValue(2.6f);
		m.stepMenus(nullptr);
		CHECK(m.polyMax.load() == 3 && voices.getValue() == 3.f);
		// RackMCP reads the patch immediately after it sets a parameter: toJson has the new setting.
		voices.setValue(4.f);
		json_t* j = m.toJson();
		CHECK(json_integer_value(json_object_get(json_object_get(j, "data"), "voices")) == 4);
		// The menu parameters are not in the saved parameter list: the patch format is as before.
		json_t* params = json_object_get(j, "params");
		for (size_t i = 0; i < json_array_size(params); i++)
			CHECK(json_integer_value(json_object_get(json_array_get(params, i), "id")) < Phona::PARAMS_LEN);
		CHECK(json_array_size(params) == (size_t) Phona::PARAMS_LEN);
		json_decref(j);

		// The text: a controller writes it as the display value, and reads it there.
		ParamQuantity* textQ = m.paramQuantities[Phona::MENU_TEXT_PARAM];
		CHECK(textQ->getDisplayValueString() == "");
		float before = setDisplay(m, Phona::MENU_TEXT_PARAM, "hello world");
		CHECK(before == 0.f && m.getLyrics() == "hello world" && text.getValue() == 1.f);
		CHECK(textQ->getDisplayValueString() == "hello world");
		m.stepMenus(nullptr);
		CHECK(m.getLyrics() == "hello world" && text.getValue() == 1.f);
		before = setDisplay(m, Phona::MENU_TEXT_PARAM, "sing a song");
		CHECK(before == 1.f && m.getLyrics() == "sing a song" && text.getValue() == 2.f);
		// Undo of RackMCP puts the old number back: the old text comes back.
		text.setValue(before);
		m.stepMenus(nullptr);
		CHECK(m.getLyrics() == "hello world" && text.getValue() == 1.f);
		text.setValue(0.f);
		j = m.toJson();
		CHECK(m.getLyrics() == "" && std::string(json_string_value(json_object_get(json_object_get(j, "data"), "lyrics"))) == "");
		json_decref(j);
		// The same text again has the same number.
		setDisplay(m, Phona::MENU_TEXT_PARAM, "sing a song");
		CHECK(text.getValue() == 2.f);
		// The text field of the menu: the parameter gets a new number, and the display value is the new text.
		m.setLyrics("typed in the menu");
		m.stepMenus(nullptr);
		CHECK(text.getValue() == 3.f && textQ->getDisplayValueString() == "typed in the menu");
		// A number with no text: no change.
		text.setValue(500.f);
		m.stepMenus(nullptr);
		CHECK(m.getLyrics() == "typed in the menu" && text.getValue() == 3.f);
		// The command: 1 runs it one time. Then the parameter is 0 again.
		clear.setValue(1.f);
		m.stepMenus(nullptr);
		CHECK(m.getLyrics() == "" && clear.getValue() == 0.f && text.getValue() == 0.f);
		m.setLyrics("stay");
		clear.setValue(0.5f);
		m.stepMenus(nullptr);
		CHECK(m.getLyrics() == "stay" && clear.getValue() == 0.f);
		// A command does not run when Rack saves or copies the module.
		clear.setValue(1.f);
		j = m.toJson();
		CHECK(m.getLyrics() == "stay");
		clear.setValue(0.f);

		// A second module with this data has the same settings, and its parameters show them.
		Phona b;
		b.model = modelPhona;
		b.params[Phona::MENU_CLEAR_PARAM].setValue(1.f); // a command that waits must not run at a load
		b.fromJson(j);
		b.stepMenus(nullptr);
		CHECK(b.polyMax.load() == 4 && b.eco.load() && !b.beatMode.load() && b.getLyrics() == "stay");
		CHECK(b.params[Phona::MENU_VOICES_PARAM].getValue() == 4.f && b.params[Phona::MENU_TEXT_PARAM].getValue() == 1.f);
		CHECK(b.paramQuantities[Phona::MENU_TEXT_PARAM]->getDisplayValueString() == "stay");
		json_t* k = b.toJson();
		CHECK(dump(json_object_get(j, "data")) == dump(json_object_get(k, "data")));
		CHECK(dump(json_object_get(j, "params")) == dump(json_object_get(k, "params")));
		json_decref(k);
		json_decref(j);
		// The patch data is stable: two reads with no change between them are the same (no PATCH_CONFLICT).
		j = b.toJson();
		b.stepMenus(nullptr);
		k = b.toJson();
		CHECK(dump(j) == dump(k));
		json_decref(j);
		json_decref(k);
		// Opt in, save, reload, then load a 2.7.0 patch over Connected.
		json_t* classic = b.toJson();
		CHECK(!json_object_get(json_object_get(classic, "data"), "connected"));
		b.params[Phona::MENU_TIMING_PARAM].setValue(1.f);
		json_t* connected = b.toJson();
		CHECK(b.timing.load() == Phona::CONNECTED && json_is_true(json_object_get(json_object_get(connected, "data"), "connected")));
		m.fromJson(connected);
		m.stepMenus(nullptr);
		CHECK(m.timing.load() == Phona::CONNECTED && m.paramQuantities[Phona::MENU_TIMING_PARAM]->getDisplayValueString() == "Connected");
		CHECK(Phona::MENU_BALANCE_PARAM == 35 && Phona::MENU_DICTION_PARAM == 36);
		CHECK(!b.vowelBalance && !b.englishDiction);
		b.params[Phona::MENU_BALANCE_PARAM].setValue(1.f);
		b.params[Phona::MENU_DICTION_PARAM].setValue(1.f);
		b.params[Phona::MENU_TIMING_PARAM].setValue(2.f);
		json_t* score = b.toJson();
		CHECK(json_is_true(json_object_get(json_object_get(score, "data"), "scoreTiming")));
		CHECK(!json_object_get(json_object_get(score, "data"), "connected"));
		m.fromJson(score);
		m.stepMenus(nullptr);
		CHECK(m.timing.load() == Phona::SCORE && m.paramQuantities[Phona::MENU_TIMING_PARAM]->getDisplayValueString() == "Score");
		CHECK(m.vowelBalance && m.englishDiction);
		json_decref(score);
		m.fromJson(classic);
		m.stepMenus(nullptr);
		CHECK(m.timing.load() == Phona::CLASSIC && m.params[Phona::MENU_TIMING_PARAM].getValue() == 0.f);
		CHECK(!m.vowelBalance && !m.englishDiction);
		auto map = Phona::makeLyricMap("quiet read [kloʊs] twinklz");
		CHECK(map.gates == 5 && map.rows.size() == 5 && map.checks == 2);
		CHECK(map.rows[0].find("quiet 1/2") != std::string::npos);
		CHECK(map.rows[2].find("also") != std::string::npos);
		CHECK(map.rows[3].find("IPA") != std::string::npos);
		CHECK(map.rows[4].find("check spelling") != std::string::npos);
		int starts[PhonaScript::SLOTS] = {0, 1}, lengths[PhonaScript::SLOTS] = {1, 2};
		auto scriptMap = Phona::makeLyricMap("see quiet", starts, lengths);
		CHECK(scriptMap.rows[1].find("Phrase 2 / 1") == 0);
		b.timing = Phona::CLASSIC;
		b.stepMenus(nullptr);
		CHECK(b.params[Phona::MENU_TIMING_PARAM].getValue() == 0.f);
		json_decref(classic);
		json_decref(connected);
		// IPA text (UTF-8, 2 bytes for each symbol) goes through the text parameter and the patch data.
		const std::string ipa = "one [\xCA\x83\xC9\x91] /tw\xC9\xAA\xC5\x8B.k\xC9\x99l/"; // one [ʃɑ] /twɪŋ.kəl/
		setDisplay(b, Phona::MENU_TEXT_PARAM, ipa);
		b.stepMenus(nullptr);
		j = b.toJson();
		const char* saved = json_string_value(json_object_get(json_object_get(j, "data"), "lyrics"));
		CHECK(b.getLyrics() == ipa && saved && ipa == saved);
		Phona d;
		d.model = modelPhona;
		d.fromJson(j);
		d.stepMenus(nullptr);
		CHECK(d.getLyrics() == ipa && d.paramQuantities[Phona::MENU_TEXT_PARAM]->getDisplayValueString() == ipa);
		json_decref(j);

		// A patch from an older version (no menu parameters, 3 voices, Full, beatbox text).
		json_error_t err;
		json_t* old = json_loads("{\"plugin\":\"Spunoza\",\"model\":\"Phona\",\"params\":[{\"id\":0,\"value\":5.0},{\"id\":13,\"value\":1.0}],"
			"\"data\":{\"beatbox\":true,\"voices\":3,\"quality\":\"full\",\"lyrics\":\"B t Pf t\"}}", 0, &err);
		Phona c;
		c.model = modelPhona;
		c.fromJson(old);
		json_decref(old);
		c.stepMenus(nullptr);
		CHECK(c.params[Phona::PITCH_PARAM].getValue() == 5.f && c.params[Phona::BODY_PARAM].getValue() == 1.f);
		CHECK(c.polyMax.load() == 3 && !c.eco.load() && c.beatMode.load() && c.getLyrics() == "B t Pf t");
		CHECK(c.params[Phona::MENU_VOICES_PARAM].getValue() == 3.f && c.params[Phona::MENU_QUALITY_PARAM].getValue() == 1.f);
		CHECK(c.params[Phona::MENU_MODE_PARAM].getValue() == 1.f && c.paramQuantities[Phona::MENU_TEXT_PARAM]->getDisplayValueString() == "B t Pf t");
		// Initialize: the defaults, and the parameters follow.
		Module::ResetEvent reset;
		c.onReset(reset);
		c.stepMenus(nullptr);
		CHECK(c.polyMax.load() == 1 && c.eco.load() && !c.beatMode.load() && c.getLyrics() == "");
		CHECK(c.params[Phona::MENU_VOICES_PARAM].getValue() == 1.f && c.params[Phona::MENU_QUALITY_PARAM].getValue() == 0.f);
		CHECK(c.params[Phona::MENU_MODE_PARAM].getValue() == 0.f && c.params[Phona::MENU_TEXT_PARAM].getValue() == 0.f);
		// Randomize does not change the menu settings.
		Module::RandomizeEvent randomize;
		c.setPolyMax(2);
		c.setLyrics("keep");
		c.stepMenus(nullptr);
		c.onRandomize(randomize);
		c.stepMenus(nullptr);
		CHECK(c.polyMax.load() == 2 && c.eco.load() && !c.beatMode.load() && c.getLyrics() == "keep");

		// Many texts: after the memory is full, the newest text is still correct.
		for (int i = 0; i < McpMenuModule::TEXT_MEMORY + 20; i++)
			setDisplay(c, Phona::MENU_TEXT_PARAM, "text " + std::to_string(i));
		c.stepMenus(nullptr);
		CHECK(c.getLyrics() == "text " + std::to_string(McpMenuModule::TEXT_MEMORY + 19));
		CHECK(c.params[Phona::MENU_TEXT_PARAM].getValue() >= 1.f && c.params[Phona::MENU_TEXT_PARAM].getValue() < McpMenuModule::TEXT_MEMORY);
		CHECK(c.paramQuantities[Phona::MENU_TEXT_PARAM]->getDisplayValueString() == c.getLyrics());
	}

	// --- Phona Script: phrases 1 to 8 are parameters 0 to 7 ---
	{
		PhonaScript s;
		CHECK(PhonaScript::PARAMS_LEN == 0 && (int) s.params.size() == PhonaScript::ALL_PARAMS_LEN && PhonaScript::ALL_PARAMS_LEN == 9);
		CHECK(s.paramQuantities[0]->name == "Menu: Phrase 1" && s.paramQuantities[7]->name == "Menu: Phrase 8");
		CHECK(s.paramQuantities[PhonaScript::MENU_CLEAR_PARAM]->name == "Action: Clear all phrases" && PhonaScript::MENU_CLEAR_PARAM == 8);
		float before = setDisplay(s, 2, "third phrase");
		CHECK(before == 0.f && s.phrase(2) == "third phrase" && s.params[2].getValue() == 1.f && s.mask.load() == 4u);
		CHECK(std::string(s.pub[2]) == "third phrase" && s.paramQuantities[2]->getDisplayValueString() == "third phrase");
		setDisplay(s, 0, "first");
		setDisplay(s, 7, "last");
		CHECK(s.mask.load() == (1u | 4u | 128u) && s.phrase(0) == "first" && s.phrase(7) == "last" && s.phrase(1) == "");
		// Each phrase has its own numbers.
		setDisplay(s, 2, "third, new");
		CHECK(s.params[2].getValue() == 2.f && s.params[0].getValue() == 1.f);
		s.params[2].setValue(1.f); // Undo
		s.stepMenus(nullptr);
		CHECK(s.phrase(2) == "third phrase");
		// The menu field changes a phrase: its parameter follows.
		s.setPhrase(4, "from the menu");
		s.stepMenus(nullptr);
		CHECK(s.params[4].getValue() == 1.f && s.paramQuantities[4]->getDisplayValueString() == "from the menu");
		// Save and load.
		json_t* j = s.dataToJson();
		PhonaScript t;
		t.dataFromJson(j);
		t.refreshMenus();
		CHECK(t.phrase(2) == "third phrase" && t.phrase(4) == "from the menu" && t.paramQuantities[7]->getDisplayValueString() == "last");
		json_t* k = t.dataToJson();
		CHECK(dump(j) == dump(k));
		json_decref(j);
		json_decref(k);
		// Clear all phrases.
		s.params[PhonaScript::MENU_CLEAR_PARAM].setValue(1.f);
		s.stepMenus(nullptr);
		CHECK(s.mask.load() == 0u && s.phrase(0) == "" && s.phrase(7) == "" && s.params[PhonaScript::MENU_CLEAR_PARAM].getValue() == 0.f);
		for (int i = 0; i < PhonaScript::SLOTS; i++)
			CHECK(s.params[i].getValue() == 0.f && s.paramQuantities[i]->getDisplayValueString() == "");
		// An empty text removes one phrase.
		setDisplay(t, 4, "");
		CHECK(t.phrase(4) == "" && t.params[4].getValue() == 0.f && (t.mask.load() & 16u) == 0u);
	}

	// --- Phona Lab: its knobs keep their numbers, then the two commands ---
	{
		PhonaLab lab;
		CHECK((int) lab.params.size() == PhonaLab::PARAMS_LEN + 2);
		CHECK(lab.paramQuantities[PhonaLab::PARAMS_LEN]->name == "Action: Copy values to the clipboard");
		CHECK(lab.paramQuantities[PhonaLab::PARAMS_LEN + 1]->name == "Action: Paste values from the clipboard");
		CHECK(lab.paramQuantities[0]->name == PhonaLab::spec(0).tip);
		// The values as text do not have the commands in them.
		CHECK(lab.valuesText().find("Action") == std::string::npos);
		// A command with a value that is not 1 does not run (a run needs the Rack window for the clipboard).
		lab.params[PhonaLab::PARAMS_LEN].setValue(0.4f);
		lab.stepMenus(nullptr);
		CHECK(lab.params[PhonaLab::PARAMS_LEN].getValue() == 0.f);
	}

	if (failures == 0) std::printf("Menu parameters: all tests pass\n");
	return failures == 0 ? 0 : 1;
}
