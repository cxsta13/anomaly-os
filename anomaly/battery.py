"""Apply the FM1 battery display to the 0.24 core after fm1-024.patch."""
from pathlib import Path
import sys

def edit(name, old, new):
    p = Path(sys.argv[1]) / name
    src = p.read_text()
    if src.count(old) != 1:
        raise ValueError((name, old))
    p.write_text(src.replace(old, new))

edit('app/app.h', '#define APP_NAME ', '#define APP_BATTERY_RAW\n#define APP_NAME ')
edit('core/h1.h', 'void h1_while_drawing(void (*fn)(void));',
     'void h1_while_drawing(void (*fn)(void));\nvoid h1_battery_source(int (*read_adc)(int *usb));')
edit('app/app.c', 'void app_init(void)', '''static int home_battery(int *usb)
{
    *usb = plat_battery() == 4;
    return (int)plat_battery_raw();
}

void app_init(void)''')
edit('app/app.c', '    h1_while_drawing(send_some);', '    h1_while_drawing(send_some);\n    h1_battery_source(home_battery);')
edit('core/ui.c', 'SMALL void h1_button(int btn,int down)', '''static int (*read_battery)(int *);
void h1_battery_source(int (*fn)(int *)) { read_battery=fn; }

static void home_charge(void)
{
    if(!read_battery)return;
    int usb=0, raw=read_battery(&usb);
    if(raw<=0)toast(usb?"BAT -- USB":"BAT --",0,0,0,-1);
    else {
        /* Estimate from the three bar thresholds. No coulomb counter. */
        int pct=((iclamp(raw,501,621)-501)*100+60)/120;
        toast("BAT ",pct,1,usb?"% USB":"%",-1);
    }
    toast_t=-1.25f;
}

SMALL void h1_button(int btn,int down)''')
edit('core/ui.c','if(page==PG_HOME)name_t=0;page=PG_HOME;break;',
     'if(page==PG_HOME)name_t=0;page=PG_HOME;home_charge();break;')
