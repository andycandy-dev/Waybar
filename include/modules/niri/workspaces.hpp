#pragma once

#include <gtkmm/button.h>
#include <json/value.h>

#include <map>
#include <regex>
#include <string>

#include "AModule.hpp"
#include "bar.hpp"
#include "modules/niri/backend.hpp"
#include "util/regex_collection.hpp"

namespace waybar::modules::niri {

class Workspaces : public AModule, public EventHandler {
 public:
  Workspaces(const std::string &, const Bar &, const Json::Value &);
  ~Workspaces() override;
  void update() override;

  std::string getRewrite(std::string window_class, std::string window_title);
  std::string &getWindowSeparator() { return m_formatWindowSeparator; }

 private:
  void onEvent(const Json::Value &ev) override;
  void doUpdate();
  Gtk::Button &addButton(const Json::Value &ws);
  std::string getIcon(const std::string &value, const Json::Value &ws);
  void parseConfig(const Json::Value &config);
  std::string getWindowsForWorkspace(uint64_t workspaceId);

  const Bar &bar_;
  Gtk::Box box_;
  // Map from niri workspace id to button.
  std::unordered_map<uint64_t, Gtk::Button> buttons_;

  std::string m_formatWindowSeparator = " ";
  std::string m_windowRewriteDefault = "?";
  bool m_deduplicateWindows = false;
  util::RegexCollection m_windowRewriteRules;
};

}  // namespace waybar::modules::niri
