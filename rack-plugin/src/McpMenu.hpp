#pragma once
#include "plugin.hpp"
#include <functional>
#include <string>
#include <vector>

// Menu settings as hidden parameters.
//
// A program that controls Rack from outside (RackMCP, a MIDI mapping module) can set only
// parameters. It cannot open the right-click menu. So each menu setting of a module also has a
// parameter with no knob on the panel. Its name starts with "Menu: " (a setting) or "Action: "
// (a command that runs one time). The menu and the parameter change the same value.
//
// Rules:
// - The menu parameters come after the panel parameters, so the numbers of the panel parameters
//   do not change.
// - The menu parameters are not saved. The module saves its settings with its own data keys, as
//   before, so old and new patches are the same.
// - A command never runs when a patch loads or when Rack makes a copy of the module.
//
// How to use it: the module is a McpMenuModule and calls menuSetting() / menuText() / menuCommand()
// and then configWithMenus() in place of config(). The widget is a McpMenuWidget.

// A setting with a number (a choice or a count).
struct McpMenuQuantity : SwitchQuantity {
	std::string getDisplayValueString() override {
		return labels.empty() ? ParamQuantity::getDisplayValueString() : SwitchQuantity::getDisplayValueString();
	}
	void setDisplayValueString(std::string text) override {
		if (labels.empty()) ParamQuantity::setDisplayValueString(text);
		else SwitchQuantity::setDisplayValueString(text);
	}
	json_t* toJson() override { return nullptr; }
	void fromJson(json_t*) override {}
};

struct McpMenuModule;

// A setting with text. The text is the display value of the parameter: a controller reads it
// there and writes it there. The number of the parameter is only a key for Undo: each text that
// the parameter had in this session has a number, and the old number gives the old text back.
struct McpTextQuantity : ParamQuantity {
	int text = 0; // index in McpMenuModule::texts
	std::string getDisplayValueString() override;
	void setDisplayValueString(std::string s) override;
	json_t* toJson() override { return nullptr; }
	void fromJson(json_t*) override {}
};

struct McpMenuModule : Module {
	using Labels = std::vector<std::string>;
	using Read = std::function<int()>;
	using Write = std::function<void(int)>;
	using ReadText = std::function<std::string()>;
	using WriteText = std::function<void(const std::string&)>;
	using Command = std::function<void(ModuleWidget*)>;

	static constexpr int TEXT_MEMORY = 1024; // texts that Undo can give back, for each text setting

	enum Kind { SETTING, TEXT, COMMAND };
	struct Binding {
		Kind kind;
		std::string name;
		int low, high;
		Labels labels;
		Read read;
		Write write;
		Command command;
		int text;  // TEXT: index in `texts`
		int last;  // SETTING: the value at the last look
	};
	struct Text {
		ReadText read;
		WriteText write;
		std::vector<std::string> memory; // memory[n] = the text for parameter value n
		int id;
	};
	std::vector<Binding> bindings;
	std::vector<Text> texts;
	int firstMenu = 0;

	// A number from `low` to `high`. With `labels`, each value has a name.
	void menuSetting(std::string name, int low, int high, Read read, Write write, Labels labels = {}) {
		bindings.push_back({SETTING, name, low, high, std::move(labels), read, write, {}, 0, 0});
	}
	// A text. `read` and `write` run on the UI thread.
	void menuText(std::string name, ReadText read, WriteText write) {
		bindings.push_back({TEXT, name, 0, TEXT_MEMORY - 1, {}, {}, {}, {}, (int) texts.size(), 0});
		texts.push_back({read, write, {std::string()}, 0});
	}
	// A command. Value 0 is idle. Value 1 runs it one time, on the UI thread.
	void menuCommand(std::string name, Command run) {
		bindings.push_back({COMMAND, name, 0, 1, {"Idle", "Run"}, {}, {}, run, 0, 0});
	}

	// In place of config(): `n` panel parameters, then one parameter for each menu entry.
	void configWithMenus(int n, int inputs, int outputs, int lights) {
		firstMenu = n;
		config(n + (int) bindings.size(), inputs, outputs, lights);
		for (size_t i = 0; i < bindings.size(); ++i) {
			Binding& b = bindings[i];
			ParamQuantity* q;
			if (b.kind == TEXT) {
				McpTextQuantity* t = configParam<McpTextQuantity>(n + i, 0.f, (float) b.high, 0.f, "Menu: " + b.name);
				t->text = b.text;
				t->snapEnabled = true;
				t->smoothEnabled = false;
				t->description = "The text is the display value of this parameter.";
				q = t;
			}
			else {
				b.last = b.read ? b.read() : 0;
				McpMenuQuantity* s = configSwitch<McpMenuQuantity>(n + i, (float) b.low, (float) b.high, (float) b.last,
					(b.kind == COMMAND ? "Action: " : "Menu: ") + b.name);
				s->labels = b.labels;
				q = s;
			}
			q->randomizeEnabled = false;
			q->resetEnabled = b.kind == COMMAND;
		}
	}

	// The number of the text `s` in the memory of text setting `t`. A new text gets a new number.
	int textNumber(Text& t, const std::string& s) {
		for (size_t i = 0; i < t.memory.size(); ++i)
			if (t.memory[i] == s) return (int) i;
		// Full: forget the old texts. Undo then cannot go back before this point.
		if ((int) t.memory.size() >= TEXT_MEMORY) t.memory.assign(1, std::string());
		if (s.empty()) return 0;
		t.memory.push_back(s);
		return (int) t.memory.size() - 1;
	}

	// The settings and the parameters agree again. A parameter writes to its setting only if
	// `acceptWrites` and the parameter changed: the menu and the panel can also change the setting.
	void syncMenuSettings(bool acceptWrites = true) {
		for (size_t i = 0; i < bindings.size(); ++i) {
			Binding& b = bindings[i];
			Param& p = params[firstMenu + i];
			float raw = p.getValue();
			if (b.kind == SETTING) {
				if (acceptWrites && raw != (float) b.last) {
					int v = (int) std::round(math::clamp(raw, (float) b.low, (float) b.high));
					if (v != b.last) b.write(v);
				}
				b.last = b.read();
				if (raw != (float) b.last) p.setValue((float) b.last);
			}
			else if (b.kind == TEXT) {
				Text& t = texts[b.text];
				// A new number (Undo, or a controller that wrote the number): the text of that number.
				if (acceptWrites && raw != (float) t.id) {
					int v = (int) std::round(raw);
					if (v >= 0 && v < (int) t.memory.size() && v != t.id) t.write(t.memory[v]);
				}
				t.id = textNumber(t, t.read());
				if (raw != (float) t.id) p.setValue((float) t.id);
			}
		}
	}

	// Once for each UI frame: the settings, then the commands.
	void stepMenus(ModuleWidget* widget) {
		syncMenuSettings();
		for (size_t i = 0; i < bindings.size(); ++i) {
			Binding& b = bindings[i];
			if (b.kind != COMMAND) continue;
			Param& p = params[firstMenu + i];
			float raw = p.getValue();
			if (raw == 0.f) continue;
			p.setValue(0.f);
			// Only the value 1 runs the command.
			if (raw == 1.f) {
				b.command(widget);
				syncMenuSettings();
			}
		}
	}

	// After a load or Initialize: the parameters show the settings, and no command runs.
	void refreshMenus() {
		for (size_t i = 0; i < bindings.size(); ++i)
			if (bindings[i].kind == COMMAND) params[firstMenu + i].setValue(0.f);
		syncMenuSettings(false);
	}

	// RackMCP reads the patch immediately after an edit, before the next UI frame. The settings
	// that a parameter changed must be in that data. Commands do not run here.
	json_t* toJson() override {
		syncMenuSettings();
		return Module::toJson();
	}
	void fromJson(json_t* root) override {
		Module::fromJson(root);
		refreshMenus();
	}
};

inline std::string McpTextQuantity::getDisplayValueString() {
	McpMenuModule* m = static_cast<McpMenuModule*>(module);
	return m ? m->texts[text].read() : std::string();
}

inline void McpTextQuantity::setDisplayValueString(std::string s) {
	McpMenuModule* m = static_cast<McpMenuModule*>(module);
	if (!m) return;
	McpMenuModule::Text& t = m->texts[text];
	t.write(s);
	// The module can change a text that it gets (for example, a length limit): use what it has now.
	t.id = m->textNumber(t, t.read());
	m->params[paramId].setValue((float) t.id);
}

// Once for each UI frame, also when the module is bypassed. Nothing of this runs on the audio thread.
struct McpMenuWidget : ModuleWidget {
	void step() override {
		if (module) static_cast<McpMenuModule*>(module)->stepMenus(this);
		ModuleWidget::step();
	}
};
