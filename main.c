#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
const double bytes_per_kb = 1024.0;
const char *const units[] = {"B", "KiB", "MiB", "GiB", "TiB"};
#else
const double bytes_per_kb = 1000.0;
const char *const units[] = {"B", "KB", "MB", "GB", "TB"};
#endif

int main(int argc, char **argv)
{
	if (argc == 1)
	{
		printf("Usage: %s <number(s)...>\n", argv[0]);
		exit(0);
	}
	for (int i = 1; i < argc; ++i)
	{
		int index = 0;
		char *end;
		double size = strtod(argv[i], &end);
		while (size >= bytes_per_kb && index < 4)
		{
			size /= bytes_per_kb;
			++index;
		}
		printf("%0.2f %s\n", size, units[index]);
	}
}
