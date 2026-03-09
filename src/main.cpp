#include <appdef.h>
#include <sdk/os/lcd.h>
#include <sdk/os/input.h>
#include <sdk/os/mem.h>
#include <sdk/os/debug.h>
#include <sdk/os/file.h>
#include <string.h>
#include <stdint.h>

APP_NAME("CodeCrafter404Draw")
APP_DESCRIPTION("A draw program")
APP_AUTHOR("Codecrafter_404")
APP_VERSION("1.0.0")

void drawFilledMidPoitnCircle(int x, int y, int radius, int color){
    for(int cy=-radius; cy<=radius; cy++)
    for(int cx=-radius; cx<=radius; cx++)
        if(cx*cx+cy*cy <= radius*radius)
            LCD_SetPixelFromPalette(x + cx, y + cy, static_cast<LCD_Palette>(color));
}

void drawBox(int x, int y, int size, uint8_t color){
    if(size <= 1){
        LCD_SetPixelFromPalette(x, y, static_cast<LCD_Palette>(color));
        return;
    }
    int minX = 0;
    int maxX = 0;
    int minY = 0;
    int maxY = 0;

    if(size % 2 != 0){
        minX = x - ((size - 1) / 2);
        minY = y - ((size - 1) / 2);
        maxX = x + ((size - 1) / 2);
        maxY = y + ((size - 1) / 2);
    }else{
        minX = x;
        minY = y;
        maxX = x + size;
        maxY = y + size;
    }
    int cX = minX;
    int cY = minY;

    while(cX <= maxX){
        while(cY <= maxY){
            LCD_SetPixelFromPalette(cX, cY, static_cast<LCD_Palette>(color));
            cY++;
        }
        cY = minY;
        cX++;
    }
}

uint16_t vbak[320 * 528];

int main() {
    bool running = true;

    struct Input_Event event __attribute__((aligned(4)));
    LCD_ClearScreen();
    LCD_Refresh();

    uint8_t pencil = 3;
    uint8_t color = 0;
    uint8_t pencilType = 0;
    bool isInfoShowing = false;

    while (running)
    {
        memset(&event, 0, sizeof(event));
        GetInput(&event, 0x0, 0x12);

        if(event.type == EVENT_KEY && event.data.key.direction == KEY_PRESSED && event.data.key.keyCode == KEYCODE_POWER_CLEAR){
            running = false;
            continue;
        }

        if(event.type == EVENT_KEY && event.data.key.direction == KEY_PRESSED){
            switch (event.data.key.keyCode)
            {
            case KEYCODE_EQUALS: // Rubber
                color = 7;
                break;
            case KEYCODE_X: // 1px
                pencil = 1;
                break;
            case KEYCODE_Y: // 3px
                pencil = 3;
                break;
            case KEYCODE_Z: // 5px
                pencil = 5;
                break;
            case KEYCODE_POWER: // 7px
                pencil = 7;
                break;
            case KEYCODE_DIVIDE: // 10px
                pencil = 10;
                break;
            case KEYCODE_OPEN_PARENTHESIS: // Black
                color = 0;
                break;
            case KEYCODE_CLOSE_PARENTHESIS: // Blue
                color = 1;
                break;
            case KEYCODE_COMMA: // Green
                color = 2;
                break;
            case KEYCODE_NEGATIVE: // Red
                color = 4;
                break;
            case KEYCODE_TIMES: // Cyan
                color = 3;
                break;
            case KEYCODE_MINUS: // Magenta
                color = 5;
                break;
            case KEYCODE_PLUS: // Yellow
                color = 6;
                break;
            case KEYCODE_EXE: // Switch between pencil types: Circle, Square
            {
                LCD_Refresh();
                pencilType = !pencilType;
                break;
            }
            default: // Show Current Color
            {
                isInfoShowing = !isInfoShowing;
                if(isInfoShowing){
                    memcpy(vbak, LCD_GetVRAMAddress(), sizeof(vbak));
                }else{
                    memcpy(LCD_GetVRAMAddress(), vbak, sizeof(vbak));
                    LCD_Refresh();
                }
                break;
            }
            }
        }

        if(isInfoShowing){
            const char* pColorName = "-- UNIMPLEMENTED --";
            switch (color)
            {
            case 0:
                pColorName = "Black";
                break;
            case 1:
                pColorName = "Blue";
                break;
            case 2:
                pColorName = "Green";
                break;
            case 3:
                pColorName = "Cyan";
                break;
            case 4:
                pColorName = "Red";
                break;
            case 5:
                pColorName = "Magenta";
                break;
            case 6:
                pColorName = "Yellow";
                break;
            case 7:
                pColorName = "Rubber";
                break;
            default:
                break;
            }

            Debug_Printf(0, 0, false, 0, "Color: %8s", pColorName);
            Debug_Printf(0, 1, false, 0, "Pencil Size: %02d", (int)pencil);
            Debug_Printf(0, 2, false, 0, "Pencil Mode: %s", !pencilType? "Circle" : "Square");
            LCD_Refresh();
        }

        if(!isInfoShowing && event.type == EVENT_TOUCH && event.data.touch_single.direction == TOUCH_HOLD_DRAG){
            if(!pencilType){
                drawFilledMidPoitnCircle(
                    (int)event.data.touch_single.p1_x,
                    (int)event.data.touch_single.p1_y,
                    (int)pencil,
                    (int)color
                );
            }else{
                drawBox(
                    (int)event.data.touch_single.p1_x,
                    (int)event.data.touch_single.p1_y,
                    (int)(pencil / 2),
                    (uint8_t)color
                );
            }
            LCD_Refresh();
        }
    }
    LCD_ClearScreen();
    Debug_SetCursorPosition(0, 0);
    Debug_PrintString("Tap On 'Menu' to exit. ", false);
    LCD_Refresh();
    return 0;
}
