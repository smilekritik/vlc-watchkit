#pragma once

#include "store.hpp"
#include <functional>
#include <memory>
#include <windows.h>

namespace addon {
enum class TrackKind { audio, subtitle };

struct MediaTrack {
    std::int64_t id;
    std::wstring name;
    bool current;
    bool operator==(const MediaTrack&) const = default;
};

struct MediaFormat {
    std::wstring codec, properties;
    bool operator==(const MediaFormat&) const = default;
};

struct MediaTag {
    std::wstring name, value;
    bool operator==(const MediaTag&) const = default;
};

struct MediaInfo {
    std::wstring title, source;
    std::vector<MediaFormat> video_formats, audio_formats;
    std::vector<MediaTrack> audio, subtitles;
    std::vector<MediaTag> tags;
};

struct UiCallbacks {
    std::function<void(std::wstring)> bookmark_saved;
    std::function<void(bool)> bookmark_closed;
    std::function<void(Bookmark)> open_bookmark;
    std::function<bool(std::size_t, std::wstring)> edit_bookmark;
    std::function<bool(std::size_t)> remove_bookmark;
    std::function<bool(Settings)> save_settings;
    std::function<void(Progress)> resume;
    std::function<void()> prompt_closed;
    std::function<void(int)> set_speed;
    std::function<void(TrackKind, std::int64_t)> select_track;
};

class Ui {
public:
    explicit Ui(UiCallbacks callbacks, bool dark);
    ~Ui();
    void owner(HWND window);
    void prompt(Progress progress, bool reopen);
    void hide_prompt();
    void reposition_prompt();
    void add_bookmark(const Bookmark& bookmark);
    void show_bookmarks(const std::vector<Bookmark>& bookmarks);
    void show_settings(const Settings& settings);
    void show_media_info(MediaInfo info, Binding shortcut);
    void update_media_info(MediaInfo info);
    void hide_media_info();
    bool media_info_open() const;
    void process(MSG& message);
    void playback_status(HWND player, std::wstring text, bool fullscreen = false);
private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
}
