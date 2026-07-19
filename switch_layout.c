// switch_layout.c
//
// Небольшая утилита для переключения раскладки клавиатуры Windows
// на английскую ("en") или русскую ("ru").
//
// Идея работы:
//
// 1. Определяем раскладку активного окна.
// 2. Если она не совпадает с требуемой,
//    программно "нажимаем" Alt+Shift.
// 3. Проверяем результат.
// 4. Повторяем несколько раз (если раскладок больше двух).
//
// Программа не использует API для непосредственной установки раскладки,
// а имитирует нажатие горячих клавиш переключения языка.
// Благодаря этому она работает так же, как пользователь.

#include <windows.h>
#include <stdio.h>
#include <string.h>

//
// PRIMARYLANGID для английского языка.
//
#define LANG_ENGLISH 0x09

//
// PRIMARYLANGID для русского языка.
//
#define LANG_RUSSIAN 0x19


//
// Сымитировать комбинацию клавиш Alt+Shift.
//
// Именно эта комбинация должна быть настроена в Windows
// как переключение раскладки.
//
// Используется функция SendInput(), которая помещает события
// клавиатуры в системную очередь ввода.
//
void press_alt_shift(void)
{
    //
    // Массив из четырех событий:
    //
    // 1. Alt   down
    // 2. Shift down
    // 3. Shift up
    // 4. Alt   up
    //
    INPUT inputs[4] = {0};

    //
    // Нажать Alt.
    //
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = VK_MENU;

    //
    // Нажать Shift.
    //
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = VK_SHIFT;

    //
    // Отпустить Shift.
    //
    inputs[2].type = INPUT_KEYBOARD;
    inputs[2].ki.wVk = VK_SHIFT;
    inputs[2].ki.dwFlags = KEYEVENTF_KEYUP;

    //
    // Отпустить Alt.
    //
    inputs[3].type = INPUT_KEYBOARD;
    inputs[3].ki.wVk = VK_MENU;
    inputs[3].ki.dwFlags = KEYEVENTF_KEYUP;

    //
    // Отправить все четыре события как одну последовательность.
    //
    SendInput(4, inputs, sizeof(INPUT));
}


//
// Получить PRIMARYLANGID текущей раскладки активного окна.
//
// В Windows раскладка принадлежит не процессу,
// а GUI-потоку (thread), поэтому сначала нужно узнать
// поток активного окна.
//
WORD get_current_lang(void)
{
    //
    // Получить дескриптор окна,
    // которое сейчас имеет фокус ввода.
    //
    HWND hwnd = GetForegroundWindow();

    //
    // Узнать идентификатор GUI-потока,
    // которому принадлежит это окно.
    //
    DWORD threadId = GetWindowThreadProcessId(hwnd, NULL);

    //
    // Получить HKL (Handle to Keyboard Layout)
    // для этого потока.
    //
    HKL hkl = GetKeyboardLayout(threadId);

    //
    // HKL содержит несколько полей.
    //
    // Младшее слово (LOWORD) содержит Language ID.
    //
    // Например:
    //
    //   0x0409  -> English (US)
    //   0x0809  -> English (UK)
    //   0x0419  -> Russian
    //
    // Нас интересует только PRIMARYLANGID:
    //
    //   English US -> 0x09
    //   English UK -> 0x09
    //   Russian    -> 0x19
    //
    // Поэтому применяем:
    //
    //     LOWORD()
    //     PRIMARYLANGID()
    //
    return PRIMARYLANGID(LOWORD((DWORD_PTR)hkl));
}


int main(int argc, char *argv[])
{
    //
    // Чтобы printf() корректно выводил UTF-8
    // в консоль Windows.
    //
    SetConsoleOutputCP(CP_UTF8);

    //
    // Проверить аргументы.
    //
    if (argc != 2)
    {
        printf("Использование: %s [en|ru]\n", argv[0]);
        return 1;
    }

    //
    // Требуемый PRIMARYLANGID.
    //
    WORD target;

    //
    // _stricmp() сравнивает строки
    // без учета регистра.
    //
    if (_stricmp(argv[1], "en") == 0)
    {
        target = LANG_ENGLISH;
    }
    else if (_stricmp(argv[1], "ru") == 0)
    {
        target = LANG_RUSSIAN;
    }
    else
    {
        printf("Используйте 'en' или 'ru'\n");
        return 1;
    }

    //
    // Если раскладок всего две,
    // обычно хватает одного переключения.
    //
    // Но если установлены, например,
    //
    //   EN
    //   RU
    //   DE
    //
    // то может понадобиться несколько Alt+Shift,
    // чтобы дойти до нужной.
    //
    int attempts = 0;
    const int max_attempts = 8;

    //
    // Пока текущая раскладка не совпадает
    // с требуемой — продолжаем переключать.
    //
    while (get_current_lang() != target &&
           attempts < max_attempts)
    {
        //
        // Имитировать Alt+Shift.
        //
        press_alt_shift();

        //
        // Windows не переключает раскладку мгновенно.
        // Даем системе немного времени.
        //
        Sleep(80);

        attempts++;
    }

    //
    // Проверяем результат.
    //
    if (get_current_lang() == target)
    {
        printf("Раскладка переключена на: %s\n", argv[1]);
        return 0;
    }
    else
    {
        printf("Не удалось переключить "
               "(раскладка %s не установлена?)\n",
               argv[1]);

        return 1;
    }
}
