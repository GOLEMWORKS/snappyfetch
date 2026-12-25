#include <stdio.h>
#include <stdlib.h>
#include <sys/utsname.h>
#include <sys/sysinfo.h>
#include <sys/statvfs.h>
#include <string.h>
#include <stdarg.h>

#define BLUE "\033[38;2;122;162;247m"
#define RESET "\033[0m"

static const char *logo[] = {
		"        /\\",
		"       /  \\",
		"      /    \\",
		"     /      \\",
		"    /   /\\   \\",
		"   /   /  \\   \\",
		"  /___/    \\___\\"
	};

static int logo_line = 0;

void print_pallete(void) {
		printf("\n%18s", "");
		
		for(int i = 0; i < 8; i++) {
				printf("\033[48;5;%dm \033[0m", i);
			}
			
		printf("\n");
	}

void print_row(const char *label, const char *format, ...) {
		const char *art = "";

		if (logo_line < 7)
			art = logo[logo_line++];

		printf(BLUE "%-18s" RESET, art);

		if (label != NULL)
			printf(BLUE "%-10s" RESET, label);

		va_list args;

		va_start(args, format);
		vprintf(format, args);
		va_end(args);

		printf("\n");
	}

void print_battery(void) {
		FILE *file = fopen("/sys/class/power_supply/BAT0/capacity", "r");
		
		if(file == NULL)
			return;
		
		int percent;
		
		if (fscanf(file, "%d", &percent) == 1) {
				print_row("Battery:", "%d%%", percent);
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
			
			print_row("OS: ", "%s %s", name, arch);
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
									
									print_row("CPU: ", "%s", model);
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
		
		print_row("Memory: ", "%.2f / %.2f GiB", used, ram);
			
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
			
			print_row(NULL, BLUE "%s@%s" RESET, user ? user : "unknown", sys.nodename);
			
			print_row(NULL, "------------------------------------------------------");
			
			print_os(sys.machine);
			print_cpu();
			
			print_row("Kernel:", "%s", sys.release);
			print_row("Desktop:", "%s", desktop ? desktop : "unknown");
			print_row("Uptime:","%ldh %ldm", info.uptime / 3600, (info.uptime % 3600) / 60);
			print_row("Disk:", "%.2f / %.2f GiB", disk_used, disk_total);

			print_battery();			
			print_memory();

			print_pallete();

			return 0;
			
	}
