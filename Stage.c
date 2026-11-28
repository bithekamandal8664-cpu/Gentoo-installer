#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/utsname.h>

int main() {
         char disk[256];          
         char partition[256];
         char DISK1[256];                    
         char PARTITION[256];

         struct utsname sys;

         if(uname(&sys) !=0) {
                  perror("uname");
                  return 1;
         }
         
         if (strcmp(sys.machine, "aarch64") == 0) {
                  system("mkdir -p \"$HOME/Gentoo/rootfs\"");
                  system("wget -qO \"$HOME/Gentoo/stage3.txt\" https://distfiles.gentoo.org/releases/arm64/autobuilds/current-stage3-arm64-openrc/latest-stage3-arm64-openrc.txt");
                  system("archive=$(awk '$1 ~ /^stage3-arm64-openrc-.*\\.tar\\.xz$/ {print $1; exit}' \"$HOME/Gentoo/stage3.txt\"); [ -n \"$archive\" ] && wget -O \"$HOME/Gentoo/stage3.tar.xz\" \"https://distfiles.gentoo.org/releases/arm64/autobuilds/current-stage3-arm64-openrc/$archive\"");
                  system("tar xpvf \"$HOME/Gentoo/stage3.tar.xz\" -C \"$HOME/Gentoo/rootfs\" --xattrs-include='*.*' --numeric-owner");
                  system("proot -0 -r ~/Gentoo/rootfs -b /dev -b /proc -w /root /bin/bash --login");
         }
         if (strcmp(sys.machine, "x86_64") == 0) {
                  printf("which partition you wanna choose? (Ext4, btrfs, xfs, other):- ");          
                  fgets(partition, sizeof(partition), stdin);    
                  partition[strcspn(partition, "\n")] = '\0';         
                  printf("which disk you want to cutely destroy? :-\n");          
                  system("lsblk -f\n");          
                  printf("please choose here:- ");          
                  fgets(disk, sizeof(disk), stdin);     
                  disk[strcspn(disk, "\n")] = '\0';         
                  printf("destroying cutely.......");          
                  snprintf(PARTITION, sizeof(PARTITION), "sudo mkfs.%s %s", partition, disk);        
                  system(PARTITION);          
                  printf("making mount folder\n");          
                  system("sudo mkdir /mnt/gentoo");
                  printf("mounting disks...");           
                  snprintf(DISK1, sizeof(DISK1), "sudo mount %s /mnt/gentoo", disk);
                  system(DISK1);
                  system("wget -qO /tmp/stage3.txt https://distfiles.gentoo.org/releases/amd64/autobuilds/current-stage3-amd64-desktop-openrc/latest-stage3-amd64-desktop-openrc.txt");
                  system("sudo wget -P /mnt/gentoo \"https://distfiles.gentoo.org/releases/amd64/autobuilds/current-stage3-amd64-desktop-openrc/$(awk '/^stage3-amd64-desktop-openrc-.*\\.tar\\.xz / {print $1; exit}' /tmp/stage3.txt)\"");
                  system("sudo tar xpvf /mnt/gentoo/stage3-*.tar.xz -C /mnt/gentoo --xattrs-include='*.*' --numeric-owner");
                  system("./Chroot");
         }
         return 0;
}
