#pragma once
#include <deque>
#include <list>
#include <vector>
#include <string>
struct Track {
	int id;
	std::string title;
	std::string singer;
	int duration;
};
class MusicManagher {
private:
	std::vector<Track> mainPlaylist;
	int nowIndex = -1;

	std::deque<Track> queue;

	std::list<Track> history;
	size_t MaxHistorySIze;
	int HistoryAdd;
	int AddedHIistory;
	const std::string HistoryFile = "history.txt";
	void AddToHistory(const Track&);
	void saveHistoryToFile() const;
public:
	MusicManagher();
	MusicManagher(size_t, int);

	void AddTrackToPlaylist(const Track&);
	void PlayTrackByNumber(int);
	void SkipTracks(int);
	void SwapTracs(int, int);

	void PlayNext(const Track&);
	void AddToQueueEnd(const Track&);
	void PlayNextInLine();

	void removeFromHistory(int trackId);

	const std::vector<Track>& getPlaylist() const; 
	const std::deque<Track>& getQueue() const;
	const std::list<Track>& getHistory() const;
	int getCurrentIndex() const;
};
