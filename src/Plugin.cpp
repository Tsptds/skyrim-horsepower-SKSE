#include "AnimEventHooks.hpp"
#include "GraphLoadHook.hpp"
#include "HitHooks.hpp"
#include "ButtonEventListener.hpp"
#include "DeathEventListener.hpp"
#include "Plugin.h"
#include "Fixes.hpp"
#include "ModConfigMenu.hpp"

using namespace SKSE;
using namespace SKSE::log;
using namespace SKSE::stl;

namespace plugin {
    std::optional<std::filesystem::path> getLogDirectory() {
        using namespace std::filesystem;
        PWSTR buf;
        SHGetKnownFolderPath(FOLDERID_Documents, KF_FLAG_DEFAULT, nullptr, &buf);
        std::unique_ptr<wchar_t, decltype(&CoTaskMemFree)> documentsPath{buf, CoTaskMemFree};
        path directory{documentsPath.get()};
        directory.append("My Games"sv);

        if (exists("steam_api64.dll"sv)) {
            if (exists("openvr_api.dll") || exists("Data/SkyrimVR.esm")) {
                directory.append("Skyrim VR"sv);
            }
            else {
                directory.append("Skyrim Special Edition"sv);
            }
        }
        else if (exists("Galaxy64.dll"sv)) {
            directory.append("Skyrim Special Edition GOG"sv);
        }
        else if (exists("eossdk-win64-shipping.dll"sv)) {
            directory.append("Skyrim Special Edition EPIC"sv);
        }
        else {
            return current_path().append("skselogs");
        }
        return directory.append("SKSE"sv).make_preferred();
    }

    void initializeLogging() {
        auto path = getLogDirectory();
        if (!path) {
            report_and_fail("Can't find SKSE log directory");
        }
        *path /= std::format("{}.log"sv, Plugin::Name);

        std::shared_ptr<spdlog::logger> log;
        if (IsDebuggerPresent()) {
            log = std::make_shared<spdlog::logger>("Global", std::make_shared<spdlog::sinks::msvc_sink_mt>());
        }
        else {
            log = std::make_shared<spdlog::logger>("Global", std::make_shared<spdlog::sinks::basic_file_sink_mt>(path->string(), true));
        }
        log->set_level(spdlog::level::info);
        log->flush_on(spdlog::level::info);

        spdlog::set_default_logger(std::move(log));
        spdlog::set_pattern(PLUGIN_LOGPATTERN_DEFAULT);
    }
}  // namespace plugin

using namespace plugin;

extern "C" DLLEXPORT bool SKSEPlugin_Load(const LoadInterface *skse) {
    initializeLogging();

    INFO("'{} {} By {}' / Skyrim '{}'", Plugin::Name, Plugin::VersionString, Plugin::Author, REL::Module::get().version().string());
    SKSE::Init(skse, {.log = false, .trampoline = true, .trampolineSize = 14 * 1});

    SKSE::GetMessagingInterface()->RegisterListener([](SKSE::MessagingInterface::Message *msg) {
        switch (msg->type) {
            case SKSE::MessagingInterface::kPostLoad:
                Hooks::AnimationEventHook::InstallAnimEventHook();
                if (Hooks::GraphLoadHook::InstallGraphManagerHooks()) {
                    INFO("Graph Load Hook Installed");
                }
                Hooks::NotifyGraphHandler::InstallGraphNotifyHook();

                Hooks::ProcessHitEvent::Install();
                // Hooks::Hit_CdPointCollector::Install();

                DEBUG("Installed Hooks");
                break;

            case SKSE::MessagingInterface::kDataLoaded:
                ModConfigMenu::SetupMenu();
                Listeners::DeathEventListener::GetSingleton()->Register();
                DEBUG("Death Event Listener Registered");
                break;

            case SKSE::MessagingInterface::kPostLoadGame:
                Util::SyncGlobalGrazeValue(ModSettings::GrazeSystem.GetValue());

                if (RE::PlayerCharacter::GetSingleton()->IsOnMount()) {
                    DEBUG("Player on mount at save load");
                    Listeners::ButtonEventListener::GetSingleton()->Register();
                    Listeners::HitEventListener::GetSingleton()->Register();
                }

                break;

            case SKSE::MessagingInterface::kPreLoadGame:
                const auto btnEventListener = Listeners::ButtonEventListener::GetSingleton();

                if (btnEventListener->SinkRegistered) {
                    DEBUG("Unregistered Button listener on game preload");
                    btnEventListener->Unregister();
                }

                // const auto hitEventListener = Listeners::HitEventListener::GetSingleton();

                // if (hitEventListener->sinkRegistered) {
                //     hitEventListener->Unregister();
                // }

                break;
        }
    });

    ModSettings::ReadINI();
    Fixes::Attacks::SetHandSwapping();
    Fixes::Compatibility::SetModJump();

    INFO("|>_{} loaded_<|", Plugin::Name);
    return true;
}