#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void man_pkgs() {
    system("emerge gui-apps/waybar gui-apps/waypaper hyprpaper gui-apps/fuzzel kitty");
}
void noctalia() {
    system("emerge gui-apps/noctalia kitty");
}
void hypr_rice() {

char shell_man_hypr[100];              
          
    printf("manual or shell?");              
    printf("\n1. manual.\n");              
    printf("2. shell.\n");              
    printf("type here (type in letters, default:2):- ");              
    fgets(shell_man_hypr, sizeof(shell_man_hypr), stdin);              
    shell_man_hypr[strlen(shell_man_hypr) -1] = '\0';              
          
    if (strstr(shell_man_hypr, "manual") != NULL)  {              
            man_pkgs();              
            chdir("hypr");              
            system("echo '\nhl.on(\"hyprland.start\", function() hl.exec_cmd(\"waybar\") end)' >> hyprland.lua");              
            system("echo '\nhl.on(\"hyprland.start\", function() hl.exec_cmd(\"waypaper --restore\") end)' >> hyprland.lua");              
    }              
          
    else if (strstr(shell_man_hypr, "shell") != NULL)  {              
            noctalia();              
            chdir("hypr");              
            system("echo '\nhl.on(\"hyprland.start\", function() hl.exec_cmd(\"qs -c noctalia-shell\") end)' >> hyprland.lua");              
    }              
    else {              
            noctalia();              
            chdir("hypr");              
            system("echo '\nhl.on(\"hyprland.start\", function() hl.exec_cmd(\"qs -c noctalia-shell\") end)' >> hyprland.lua");              
    }

}
void niri_rice() {

char shell_man_niri[100];              
          
    printf("shell or manual\n");              
    printf("1. shell\n");              
    printf("2. manual\n");              
    printf("Type here  (type in letters, default=1):- ");              
    fgets(shell_man_niri, sizeof(shell_man_niri), stdin);              
    shell_man_niri[strcspn(shell_man_niri, "\n") ] = '\0';              
          
    if (strstr(shell_man_niri, "shell") != NULL) {              
            noctalia();              
            chdir("niri");              
            system("echo 'spawn-sh-at-startup= \"qs -c noctalia-shell\"' >> config.kdl");              
    }              
    else if (strstr(shell_man_niri, "manual") != NULL) {              
            man_pkgs();              
            chdir("niri");              
            system("echo 'spawn-sh-at-startup= \"waybar\"' >> config.kdl");              
            system("echo 'spawn-sh-at-startup = \"waypaper --restore\"' >> config.kdl");              
    }              
    else {              
            noctalia();              
            chdir("niri");              
            system("echo 'spawn-sh-at-startup = \"qs -c noctalia-shell\"' >> config.kdl");        
    }

}
int main() {
    char confirmation[100];

    printf("which window manager you want to rice?\n");              
    printf("1. hyprland\n");              
    printf("2. niri\n");              
    printf("type here (in numbers, default: 1): ");              
    fgets(confirmation, sizeof(confirmation), stdin);              
    confirmation[strcspn(confirmation, "\n") ] = '\0';              
          
    switch (confirmation[0]) {              
                    case '1':              
                            hypr_rice();              
                            break;              
                    case '2':              
                            niri_rice();              
                            break;              
                    default:              
                            hypr_rice();              
                            break;              
    }              
    return 0;

}
