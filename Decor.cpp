/*
 * новогоднее оформление
 *
 * реализация цветных рисунков: ёлочки над полем и картинка главного меню
 */

#include <cstddef>
#include <iostream>
#include "Decor.h"
#include "Render.h"

const char* GetArtCode(const char letter) {
    if (letter == 'g') {
        return GetGreenCode(true);
    }
    if (letter == 'r') {
        return GetRedCode(true);
    }
    if (letter == 'y') {
        return GetYellowCode(true);
    }
    if (letter == 'c') {
        return GetCyanCode(true);
    }
    if (letter == 'm') {
        return GetMagentaCode(true);
    }
    return "";
}

void PrintArtLine(const char* text, const char* mask) {
    char current = ' ';
    for (std::size_t i = 0; text[i] != '\0'; ++i) {
        // код цвета печатается только тогда, когда буква маски меняется
        if (mask[i] != current) {
            current = mask[i];
            std::cout << GetResetCode(true) << GetArtCode(current);
        }
        std::cout << text[i];
    }
    std::cout << GetResetCode(true) << '\n';
}

void PrintGameTop(const bool useColor) {
    std::cout << GetClearCode();
    if (!useColor) {
        return;
    }
    // пять ёлочек стоят над полем, звезды сверху, игрушки пестрые, вокруг снег
    PrintArtLine("  *      *   .   *       *   '   *       *     .",
                 "  c      y   c   y       y   c   y       y     c");
    PrintArtLine("    .   /o\\     /o\\  *  /o\\     /o\\  .  /o\\ *",
                 "    c   grg     gmg  c  gcg     gyg  c  grg c");
    PrintArtLine(" '     /O@o\\ ' /*Oo\\   /O@o\\   /*Oo\\   /O@o\\     .",
                 " c     gycmg c grycg   gmryg   gcmrg   gycmg     c");
    PrintArtLine("      /*OoO@\\ /O@o*O\\ /*OoO@\\ /O@o*O\\ /*OoO@\\",
                 "      grycmrg gmrycmg gcmrycg gycmryg grycmrg");
}

void PrintMenuTop(const bool useColor) {
    std::cout << GetClearCode();
    if (!useColor) {
        return;
    }
    // три ёлки с игрушками, снег сверху, стволы и снежная земля снизу
    PrintArtLine("  *   .     '      *        .       *",
                 "  c   c     c      y        c       c");
    PrintArtLine(" '        .       /o\\     .    *",
                 " c        c       gmg     c    c");
    PrintArtLine("    .            /*Oo\\       '     .",
                 "    c            grycg       c     c");
    PrintArtLine("    *           /O@o*O\\           *",
                 "    y           gmrycmg           y");
    PrintArtLine("   /o\\         /oO@o*Oo\\         /o\\",
                 "   grg         grycmrycg         gcg");
    PrintArtLine("  /O@o\\       /O@o*OoO@o\\       /O@o\\",
                 "  gycmg       gmrycmrycmg       gmryg");
    PrintArtLine(" /*OoO@\\     /*OoO@o*OoO@\\     /*OoO@\\",
                 " grycmrg     grycmrycmrycg     gcmrycg");
    PrintArtLine("/o*OoO@o\\   /o*OoO@o*OoO@o\\   /o*OoO@o\\",
                 "gycmrycmg   gmrycmrycmrycmg   gmrycmryg");
    PrintArtLine("    |              |              |",
                 "    y              y              y");
    PrintArtLine("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~",
                 "ccccccccccccccccccccccccccccccccccccccc");
}
