#include <iostream>
#include "MusicManager.h"
int main() {
        // Создаём менеджер: лимит истории M = 4, сохранение в history.txt каждые K = 2 трека
        MusicManagher player(4, 2);

        // 1. Заполняем основной плейлист
        player.AddTrackToPlaylist({ 1, "title 1", "singer 1", 125});
        player.AddTrackToPlaylist({ 2, "title 2", "singer 2", 109});
        player.AddTrackToPlaylist({ 3, "title 3", "singer 3", 140});
        player.AddTrackToPlaylist({ 4, "title 4", "singer 4", 9});

        // 2. Тестируем основной плейлист (нумерация треков для пользователя начинается с 1)
        std::cout << "playlist test\n";
        player.PlayTrackByNumber(1);
        player.SkipTracks(2);
        player.SwapTracs(1, 2);

        // 3. Тестируем очередь "Играть далее"
        std::cout << "\nqueue test\n";
        player.AddToQueueEnd({ 5, "title 5", "singer 5", 233});
        player.PlayNext({ 6, "title 6", "singer 6", 200});

        player.PlayNextInLine();
        player.PlayNextInLine();

        // 4. Выводим текущую историю прослушиваний через геттер getHistory()
        std::cout << "\nlistening history (4 max)\n";
        for (const auto& track : player.getHistory()) {
            std::cout << "[" << track.id << "] " << track.title
                << " (" << track.singer << ") - " << track.duration << " s\n";
        }

        // 5. Проверяем удаление конкретного трека из истории и обновление history.txt
        std::cout << "\ndelete track from history\n";
        player.removeFromHistory(3);

        std::cout << "\nhistory after delete\n";
        for (const auto& track : player.getHistory()) {
            std::cout << "[" << track.id << "] " << track.title
                << " (" << track.singer << ") - " << track.duration << " s\n";
        }
        return 0;
}