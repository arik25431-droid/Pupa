#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <thread>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <random>

// --- Конфигурация и Цвета (ANSI Escape Codes) ---
#define RESET       "\033[0m"
#define BOLD        "\033[1m"
#define DIM         "\033[2m"
#define RED         "\033[31m"
#define GREEN       "\033[32m"
#define YELLOW      "\033[33m"
#define BLUE        "\033[34m"
#define MAGENTA     "\033[35m"
#define CYAN        "\033[36m"
#define WHITE       "\033[37m"
#define BLACK       "\033[30m"
#define BG_BLACK    "\033[40m"
#define BG_RED      "\033[41m"
#define BG_GREEN    "\033[42m"

// Позиционирование курсора
void gotoxy(int x, int y) {
    std::cout << "\033[" << y << ";" << x << "H" << std::flush;
}

void hideCursor() {
    std::cout << "\033[?25l" << std::flush;
}

void showCursor() {
    std::cout << "\033[?25h" << std::flush;
}

void clearScreen() {
    std::cout << "\033[2J\033[H" << std::flush;
}

// --- Структуры данных ---

struct Message {
    std::string sender;
    std::string text;
    bool isMe;
    bool isGlitched; // Флаг для искажения текста
};

struct Contact {
    std::string name;
    std::string status;
    bool isOnline;
};

// --- Глобальные переменные состояния ---
int termWidth = 100;
int termHeight = 30;
std::mt19937 rng(time(0));

// --- Утилиты ---

int randomInt(int min, int max) {
    std::uniform_int_distribution<int> dist(min, max);
    return dist(rng);
}

std::string glitchText(const std::string& text) {
    std::string result = "";
    const std::string glitches = "█▒▓░▲▼►◄╔╗║╚╝═╬";
    for (char c : text) {
        if (randomInt(0, 10) > 7) { // 30% шанс искажения
            result += glitches[randomInt(0, glitches.size() - 1)];
        } else {
            result += c;
        }
    }
    return result;
}

// --- Экран Загрузки ---

void runLoadingScreen() {
    clearScreen();
    hideCursor();
    
    int centerX = termWidth / 2 - 15;
    int centerY = termHeight / 2;

    std::cout << BG_BLACK << RED;
    clearScreen();
    
    double progress = 0.0;
    while (progress < 100.0) {
        // Нелинейное движение
        double jump = randomInt(1, 5);
        if (randomInt(0, 100) > 80) jump = 0; // Остановки
        if (randomInt(0, 100) > 95) jump = -2; // Откат назад (глитч)
        
        progress += jump;
        if (progress > 100) progress = 100;
        if (progress < 0) progress = 0;

        gotoxy(centerX, centerY - 2);
        std::cout << BOLD << "INITIALIZING SYSTEM..." << RESET;

        gotoxy(centerX, centerY);
        std::cout << "[";
        int barWidth = 30;
        int filled = (int)(progress / 100.0 * barWidth);
        
        for (int i = 0; i < barWidth; ++i) {
            if (i < filled) {
                if (randomInt(0, 10) > 8) std::cout << RED << "█" << RESET;
                else std::cout << GREEN << "█" << RESET;
            } else {
                std::cout << DIM << "░" << RESET;
            }
        }
        std::cout << "] " << (int)progress << "%";

        // Случайные глитч-сообщения внизу
        if (randomInt(0, 100) > 90) {
            gotoxy(randomInt(1, termWidth - 10), randomInt(1, termHeight - 1));
            std::cout << DIM << RED << "ERROR: SECTOR " << randomInt(1, 99) << RESET;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(randomInt(50, 150)));
    }

    gotoxy(centerX, centerY + 2);
    std::cout << CYAN << "CONNECTION ESTABLISHED." << RESET << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(1));
}

// --- Основной Класс Приложения ---

class HorrorMessenger {
private:
    std::vector<Message> messages;
    std::vector<Contact> contacts;
    int selectedContactIndex = 0;
    int scrollOffset = 0;
    bool running = true;
    std::string currentInput = "";
    int horrorLevel = 0; // Нарастание ужаса

public:
    bool isRunning() const { return running; }
    void stop() { running = false; }
    
    HorrorMessenger() {
        // Инициализация контактов
        contacts.push_back({"MAX_ADMIN", "Online", true});
        contacts.push_back({"Unknown_0x4F", "Typing...", true});
        contacts.push_back({"DECEASED_USER", "Last seen: Never", false});
        contacts.push_back({"SYSTEM_CORE", "Maintaining...", true});

        // Начальные сообщения
        messages.push_back({"SYSTEM_CORE", "Welcome to M.A.X. Terminal v6.6", false, false});
        messages.push_back({"SYSTEM_CORE", "Do not look behind you.", false, false});
    }

    void drawBorder(int x, int y, int w, int h, const std::string& title) {
        gotoxy(x, y);
        std::cout << "╔";
        for (int i = 0; i < w - 2; ++i) std::cout << "═";
        std::cout << "╗";

        for (int i = 1; i < h - 1; ++i) {
            gotoxy(x, y + i);
            std::cout << "║";
            gotoxy(x + w - 1, y + i);
            std::cout << "║";
        }

        gotoxy(x, y + h - 1);
        std::cout << "╚";
        for (int i = 0; i < w - 2; ++i) std::cout << "═";
        std::cout << "╝";

        // Заголовок
        gotoxy(x + 2, y);
        std::cout << " " << title << " ";
    }

    void drawSidebar() {
        int sideX = termWidth - 30;
        int sideY = 1;
        int sideW = 29;
        int sideH = termHeight - 2;

        drawBorder(sideX, sideY, sideW, sideH, "CONTACTS");

        for (size_t i = 0; i < contacts.size(); ++i) {
            int yPos = sideY + 2 + i;
            if (yPos >= sideY + sideH - 2) break;

            gotoxy(sideX + 2, yPos);
            if ((int)i == selectedContactIndex) {
                std::cout << BG_RED << BLACK << ">>" << RESET;
                std::cout << " ";
            } else {
                std::cout << "  ";
            }

            std::string name = contacts[i].name;
            if (!contacts[i].isOnline) {
                std::cout << DIM << name.substr(0, 15) << RESET;
            } else {
                std::cout << GREEN << name.substr(0, 15) << RESET;
            }
        }

        // Настройки внизу сайдбара
        gotoxy(sideX + 2, sideY + sideH - 4);
        std::cout << DIM << "[↑↓] Nav [Enter] Select" << RESET;
        gotoxy(sideX + 2, sideY + sideH - 3);
        std::cout << DIM << "[ESC] Quit" << RESET;
        
        // Статус системы
        gotoxy(sideX + 2, sideY + sideH - 2);
        std::cout << RED << "SANITY: " << (100 - horrorLevel) << "%" << RESET;
    }

    void drawChatArea() {
        int chatW = termWidth - 32;
        int chatH = termHeight - 6; // Оставляем место для ввода
        
        drawBorder(1, 1, chatW, chatH, "SECURE_CHANNEL_01");

        // Отрисовка сообщений
        int yOffset = 3;
        for (size_t i = scrollOffset; i < messages.size(); ++i) {
            if (yOffset >= chatH - 1) break;

            const auto& msg = messages[i];
            std::string displayText = msg.text;
            
            // Эффект глитча для старых сообщений или при высоком уровне ужаса
            if (msg.isGlitched || (horrorLevel > 50 && randomInt(0, 100) > 80)) {
                displayText = glitchText(displayText);
            }

            gotoxy(3, 1 + yOffset);
            if (msg.isMe) {
                std::cout << DIM << "[" << msg.sender << "]" << RESET;
                std::cout << " " << displayText;
            } else {
                std::cout << RED << BOLD << "[" << msg.sender << "]" << RESET;
                std::cout << " " << displayText;
            }
            yOffset++;
        }
    }

    void drawInputArea() {
        int inputY = termHeight - 4;
        int inputW = termWidth - 32;

        drawBorder(1, inputY, inputW, 4, "INPUT_STREAM");

        gotoxy(3, inputY + 1);
        std::cout << "> " << currentInput;
        
        // Очистка остатков строки при редактировании
        int len = currentInput.length();
        gotoxy(3 + len + 2, inputY + 1);
        std::cout << "                    "; // Очистка буфера
        gotoxy(3 + len + 2, inputY + 1); // Возврат курсора
    }

    void processHorrorEvents() {
        // Случайные события
        if (randomInt(0, 1000) > 995) {
            // Мигание экрана
            clearScreen();
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            render();
            horrorLevel = std::min(100, horrorLevel + 5);
        }

        // Самописные сообщения от "системы"
        if (messages.size() > 0 && randomInt(0, 1000) > 998) {
            std::vector<std::string> creepyPhrases = {
                "Я вижу тебя.",
                "Не оборачивайся.",
                "Файл поврежден... как и ты.",
                "ПОМОГИТЕ МНЕ.",
                "01001000 01000101 01001100 01010000"
            };
            std::string phrase = creepyPhrases[randomInt(0, creepyPhrases.size() - 1)];
            messages.push_back({"UNKNOWN", phrase, false, true});
            
            // Автопрокрутка вниз
            scrollOffset = std::max(0, (int)messages.size() - 10);
        }
    }

    void render() {
        clearScreen();
        drawChatArea();
        drawSidebar();
        drawInputArea();
        gotoxy(3 + currentInput.length() + 2, termHeight - 3); // Курсор в поле ввода
    }

    void run() {
        runLoadingScreen();
        clearScreen();
        hideCursor();
        
        char key;
        while (running) {
            render();
            processHorrorEvents();
            
            // Чтение ввода (упрощенное, без ncurses, через getchar)
            // В реальном проекте лучше использовать getch() из conio.h (Windows) или termios (Linux)
            // Здесь используем простой цикл с задержкой для имитации
            
            #ifdef _WIN32
                #include <conio.h>
                if (_kbhit()) {
                    key = _getch();
                    handleInput(key);
                }
            #else
                // Для Linux/Mac нужна настройка терминала в raw mode
                // Для простоты примера используем блокирующий ввод с таймаутом эмуляцией
                // Но в рамках одного файла без сложных флагов компиляции:
                // Примечание: этот блок требует настройки termios для корректной работы без Enter
                // Чтобы код был переносимым и рабочим "из коробки" в примере, 
                // мы сделаем упрощенную обработку.
                
                // ВНИМАНИЕ: Для полноценной работы стрелок и мгновенной реакции 
                // в Linux нужен режим raw. Добавим минимальную реализацию ниже.
            #endif
            
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        showCursor();
        clearScreen();
    }

    void handleInput(char key) {
        if (key == 27) { // ESC
            stop();
            return;
        }

        // Обработка стрелок (в Windows getch возвращает 0 или 224 сначала)
        // Для кроссплатформенности в этом примере упростим:
        // WASD для навигации, Enter для отправки
        
        if (key == 'w' || key == 'W') {
            if (selectedContactIndex > 0) selectedContactIndex--;
        } else if (key == 's' || key == 'S') {
            if (selectedContactIndex < contacts.size() - 1) selectedContactIndex++;
        } else if (key == 'a' || key == 'A') {
            if (scrollOffset > 0) scrollOffset--;
        } else if (key == 'd' || key == 'D') {
            if (scrollOffset < messages.size()) scrollOffset++;
        } else if (key == 13) { // Enter
            if (!currentInput.empty()) {
                messages.push_back({"ME", currentInput, true, false});
                currentInput = "";
                scrollOffset = std::max(0, (int)messages.size() - 10);
                
                // Реакция на определенные слова
                if (currentInput.find("help") != std::string::npos || currentInput.find("помоги") != std::string::npos) {
                    horrorLevel = 100;
                    messages.push_back({"SYSTEM", "HELP IS NOT AVAILABLE HERE.", false, true});
                }
            }
        } else if (key == 127 || key == 8) { // Backspace
            if (!currentInput.empty()) currentInput.pop_back();
        } else if (key >= 32 && key <= 126) { // Printable chars
            currentInput += key;
        }
    }
};

// --- Точка входа с настройкой терминала для Linux ---

#ifdef __linux__
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>

struct termios orig_termios;

void disableRawMode() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
    showCursor();
}

void enableRawMode() {
    tcgetattr(STDIN_FILENO, &orig_termios);
    atexit(disableRawMode);
    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ECHO | ICANON);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    hideCursor();
}

char readKey() {
    char c;
    if (read(STDIN_FILENO, &c, 1) == -1) exit(0);
    
    // Обработка последовательностей стрелок
    if (c == '\033') {
        char seq[3];
        if (read(STDIN_FILENO, &seq[0], 1) != 1) return c;
        if (read(STDIN_FILENO, &seq[1], 1) != 1) return c;
        
        if (seq[0] == '[') {
            if (seq[1] == 'A') return 'w'; // Up
            if (seq[1] == 'B') return 's'; // Down
            if (seq[1] == 'D') return 'a'; // Left
            if (seq[1] == 'C') return 'd'; // Right
        }
    }
    return c;
}
#endif

int main() {
    #ifdef __linux__
        enableRawMode();
    #endif

    HorrorMessenger app;
    
    // Переопределяем цикл ввода для поддержки сырых кодов клавиш
    // Вставим логику чтения внутрь класса через дружественную функцию или просто здесь
    
    // Запускаем загрузку и основной цикл вручную, чтобы контролировать ввод
    runLoadingScreen();
    clearScreen();
    hideCursor();
    
    HorrorMessenger messenger;
    char key;
    
    while (messenger.isRunning()) {
        messenger.render();
        messenger.processHorrorEvents();
        
        #ifdef _WIN32
            if (_kbhit()) {
                key = _getch();
                if (key == 0 || key == 224) { // Special key prefix
                    key = _getch();
                    if (key == 72) key = 'w';
                    if (key == 80) key = 's';
                    if (key == 75) key = 'a';
                    if (key == 77) key = 'd';
                }
                messenger.handleInput(key);
            }
        #elif defined(__linux__)
            key = readKey();
            messenger.handleInput(key);
        #else
            // Fallback for other systems (basic)
            std::cin >> key; 
            messenger.handleInput(key);
        #endif
        
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
    }

    #ifdef __linux__
        disableRawMode();
    #endif
    
    showCursor();
    clearScreen();
    std::cout << "SESSION TERMINATED." << std::endl;

    return 0;
}
