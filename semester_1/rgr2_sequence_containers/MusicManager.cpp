#include "MusicManager.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <utility>
void MusicManagher::AddToHistory(const Track& track) {
    history.push_front(track);
    if (history.size() > MaxHistorySIze) {
        history.pop_back();
    }

    AddedHIistory++;
    if (AddedHIistory >= HistoryAdd) {
        saveHistoryToFile();
        AddedHIistory = 0;
    }
}

void MusicManagher::saveHistoryToFile() const {
    std::ofstream out(HistoryFile);
    if (!out.is_open()) {
        throw "File open error";
    }
    for (const auto& track : history) {
        out << "[" << track.id << "] " << track.title
            << " (" << track.singer << ") - " << track.duration << "s\n";
    }
    out.close();
}

MusicManagher::MusicManagher()
    : MaxHistorySIze(10), HistoryAdd(1), AddedHIistory(0) {
}

MusicManagher::MusicManagher(size_t maxHistoryM, int saveEveryK)
    : MaxHistorySIze(maxHistoryM), HistoryAdd(saveEveryK), AddedHIistory(0) {
}

void MusicManagher::AddTrackToPlaylist(const Track& track) {
    mainPlaylist.push_back(track);
}
void MusicManagher::PlayTrackByNumber(int n) {
    int index = n - 1; 
    if (index < 0 || index >= static_cast<int>(mainPlaylist.size())) {
        std::cout << "Track not found: " << n << "\n";
        return;
    }
    nowIndex = index;
    std::cout << "Playing from playlist: [" << mainPlaylist[nowIndex].id << "] "
        << mainPlaylist[nowIndex].title << " (" << mainPlaylist[nowIndex].singer << ")\n";
    AddToHistory(mainPlaylist[nowIndex]);
}
void MusicManagher::SkipTracks(int step) {
    if (mainPlaylist.empty()) {
        std::cout << "Playlist is empty\n";
        return;
    }
    if (nowIndex == -1) {
        nowIndex = 0;
    }
    int newIndex = nowIndex + step;
    if (newIndex < 0) {
        newIndex = 0;
    }
    if (newIndex >= static_cast<int>(mainPlaylist.size())) {
        newIndex = static_cast<int>(mainPlaylist.size()) - 1;
    }
    nowIndex = newIndex;
    std::cout << "Now playing: [" << mainPlaylist[nowIndex].id << "] "
        << mainPlaylist[nowIndex].title << " (" << mainPlaylist[nowIndex].singer << ")\n";
    AddToHistory(mainPlaylist[nowIndex]);
}
void MusicManagher::SwapTracs(int num1, int num2) {
    int track1 = num1 - 1;
    int track2 = num2 - 1;
    if (track1 < 0 || track1 >= static_cast<int>(mainPlaylist.size()) ||
        track2 < 0 || track2 >= static_cast<int>(mainPlaylist.size())) {
        std::cout << "Bad track numbers\n";
        return;
    }
    std::swap(mainPlaylist[track1], mainPlaylist[track2]);
    std::cout << "Swapped tracks " << num1 << " and " << num2 << "\n";
}
void MusicManagher::PlayNext(const Track& track) {
    queue.push_front(track);
    std::cout << "Added to front: " << track.title << "\n";
}
void MusicManagher::AddToQueueEnd(const Track& track) {
    queue.push_back(track);
    std::cout << "Added to back: " << track.title << "\n";
}
void MusicManagher::PlayNextInLine() {
    if (!queue.empty()) {
        Track nextTrack = std::move(queue.front());
        queue.pop_front();
        std::cout << "Playing next: [" << nextTrack.id << "] "
            << nextTrack.title << " (" << nextTrack.singer << ")\n";
        AddToHistory(nextTrack);
    }
    else {
        SkipTracks(1);
    }
}
void MusicManagher::removeFromHistory(int trackId) {
    size_t oldSize = history.size();

    history.remove_if([trackId](const Track& t) {
        return t.id == trackId;
        });

    if (history.size() < oldSize) {
        std::cout << "Removed from history: " << trackId << "\n";
        saveHistoryToFile();
    }
    else {
        std::cout << "Not in history: " << trackId << "\n";
    }
}
const std::vector<Track>& MusicManagher::getPlaylist() const {
    return mainPlaylist;
}

const std::deque<Track>& MusicManagher::getQueue() const {
    return queue;
}

const std::list<Track>& MusicManagher::getHistory() const {
    return history;
}

int MusicManagher::getCurrentIndex() const {
    return nowIndex;
}
