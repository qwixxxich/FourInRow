#pragma once

/*
 * ввод игрока
 *
 * читает строку, разбирает ход и пункт меню, ведет диалоги выбора пункта,
 * хода и имен
 */

#include <cstddef>
#include <cstdint>
#include <string>

// типы других модулей, здесь они нужны только по ссылке
class Game;
struct PlayerColors;

// итог чтения строки: строка прочитана, строка слишком длинная, ввод кончился,
// сбой потока
enum class ReadStatus { Ok, TooLong, End, Error };

// что ввел игрок во время партии
enum class MoveKind { Empty, Invalid, Column, Menu, Save, Quit };

// что ввел игрок в главном меню
enum class MenuItem { Empty, Invalid, Names, Play, Load, Scores, Colors, Exit };

// чем закончился диалог
enum class InputStatus { Done, Back, Quit };

// возвращает номер первого символа строки, который не пробел и не табуляция
// если таких символов нет, возвращает размер строки
std::size_t FindTextBegin(const std::string& line);

// возвращает номер за последним символом строки, который не пробел и не
// табуляция, результат не меньше begin
std::size_t FindTextEnd(const std::string& line, const std::size_t begin);

// true, если ввод кончился: обычный конец или сбой потока
bool IsInputEnded(const ReadStatus status);

// читает строку, снимает символ возврата каретки и пробелы по краям
// при Ok в outLine лежит текст, при TooLong текст не поместился, при End ввод
// кончился, при Error сбой потока, в трех последних случаях outLine пуст
// контракт: outLine не равно nullptr и вмещает capacity байт, capacity не
// меньше единицы
ReadStatus ReadLine(char* outLine, const std::size_t capacity);

// true, если text это один символ lower или upper
// контракт: text не равно nullptr и оканчивается нуль символом
bool IsCommand(const char* text, const char lower, const char upper);

// разбирает ввод во время партии, при Column в outColumn лежит цифра от 1 до 7
// контракт: text не равно nullptr и оканчивается нуль символом
MoveKind ParseMove(const char* text, int32_t& outColumn);

// разбирает ввод в главном меню
// контракт: text не равно nullptr и оканчивается нуль символом
MenuItem ParseMenuChoice(const char* text);

// читает пункт главного меню, пока он не станет верным, конец ввода дает Exit
MenuItem ReadMenuChoice(const bool useColor);

// читает пункт от 0 до lastOption (до 9), m дает 0, q и конец ввода дают -1
int32_t ReadSubmenuChoice(const int32_t lastOption, const bool useColor);

// читает ход или команду во время партии, пока она не станет верной
// конец ввода дает Quit
MoveKind ReadMove(const Game& game, const PlayerColors& colors,
                  int32_t& outColumn);

// ждет нажатия Enter, чтобы итог партии, таблица или сообщение не пропали при
// очистке экрана, введенный текст не важен, конец ввода тоже снимает паузу
void ReadPause(const bool useColor);

// читает одно имя, otherName это имя другого игрока или nullptr
// при Done имя записано в outName, при Back игрок ввел m, при Quit выход
// контракт: currentName и outName не равны nullptr, строки оканчиваются нуль
// символом, outName вмещает capacity байт, capacity не меньше единицы
InputStatus ReadName(const int32_t playerNumber, const char* currentName,
                     const char* otherName, const bool useColor,
                     char* outName, const std::size_t capacity);

// читает имена обоих игроков и записывает их в партию, только если приняты оба
InputStatus ReadNames(Game& game, const bool useColor);
