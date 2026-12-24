#include <stdio.h>
#include <stdlib.h>
#include <sys/utsname.h>
#include <sys/sysinfo.h>
#include <sys/statvfs.h>
#include <string.h>

#define BLUE "\033[38;2;122;162;247m"
#define RESET "\033[0m"

void print_battery(void) {
		FILE *file = fopen("/sys/class/power_supply/BAT0/capacity", "r");
		
		if(file == NULL)
			return;
		
		int percent;
		
		if (fscanf(file, "%d", &percent) == 1) {
				printf(BLUE "Battery:  " RESET "%d%%\n", percent);
			}
			fclose(file);
	}

void print_os(const char *arch) {
	FILE *file = fopen("/etc/os-release", "r");
		
		if (file == NULL)
			return;
			
		char line[256];
		char name[128] = "Linux";
		
		while (fgets(line, sizeof(line), file)) {
					if(sscanf(line, "PRETTY_NAME=\"%127[^\"]\"", name) == 1)
						break;
			}
			fclose(file);
			
			printf(BLUE "OS:   " RESET "%s %s\n", name, arch);
}

void print_cpu(void) {
		FILE *file = fopen("/proc/cpuinfo", "r");
		
		if (file == NULL)
			return;
			
		char line[256];
		
		while (fgets(line, sizeof(line), file)) {
					if(strncmp(line, "model name", 10) == 0) {
							char *model = strchr(line, ':');
							
							if (model != NULL) {
									model++;
									
									while (*model == ' ' || *model == '\t')
										model++;
										
									model[strcspn(model, "\n")] = '\0';
									
									printf(BLUE "CPU:    " RESET "%s\n", model);
								}
								
								break;
						}
			}
			
			fclose(file);
	}

void print_memory(void) {
		FILE *file = fopen("/proc/meminfo", "r");
		
		if (file == NULL)
			return;
			
		char line[256];
		unsigned long total = 0;
		unsigned long available = 0;
		
		while (fgets(line, sizeof(line), file)) {
				sscanf(line, "MemTotal: %lu", &total);
				sscanf(line, "MemAvailable: %lu", &available);
			}
		
		fclose(file);
		
		if (total == 0 || available > total)
			return;
			
		double used = (total - available) / 1048576.0;
		double ram = total / 1048576.0;
		
		printf(BLUE "Memory: " RESET "%.2f / %.2f GiB\n", used, ram);
			
	}

int main(void) {
		struct utsname sys;
		struct sysinfo info;
		struct statvfs disk;
		
		if (uname(&sys) != 0 || 
			sysinfo(&info) != 0 || 
			statvfs("/", &disk) != 0) {
			perror("System information by snappyfetch");
					return 1;
			}
			
			const char *user = getenv("USER");
			const char *desktop = getenv("XDG_CURRENT_DESKTOP");
			
			double gib = 1024.0 * 1024 * 1024;
			
			double disk_total = (double)disk.f_blocks * disk.f_frsize /gib;
			
			double disk_used = (double)(disk.f_blocks - disk.f_bfree) * disk.f_frsize / gib;
			
			printf(BLUE "%s@%s\n" RESET, user ? user : "unknown", sys.nodename);
			
			printf("------------------------------------------------------\n");
			
			printf(BLUE "System:  " RESET "%s %s\n", sys.sysname, sys.machine);
			
			print_os(sys.machine);
			print_cpu();
			
			printf(BLUE "Kernel:  " RESET "%s\n", sys.release);
			printf(BLUE "Desktop:  " RESET "%s\n", desktop ? desktop : "unknown");
			printf(BLUE "Uptime:  " RESET "%ldh %ldm\n", info.uptime / 3600, (info.uptime % 3600) / 60);
			printf(BLUE "Disk:  " RESET "%.2f / %.2f GiB\n", disk_used, disk_total);

			print_battery();			
			print_memory();

			return 0;
			
	}
