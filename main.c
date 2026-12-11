#include <stdio.h>
#include <stdlib.h>
#include <io.h>

#include "getopt.h"

#ifdef _WIN32
const char path_sep = '\\';
#else
const char path_sep = '/';
#endif

char *basename(char *path)
{
	int i = 0;
	char c = path[i];
	int last_slash_index = -1;
	while (c != '\0')
	{
		if (c == path_sep)
		{
			last_slash_index = i;
		}
		++i;
		c = path[i];
	}
	return path + last_slash_index + 1;
}

enum e_unit
{
	platform_default = 0,
	SI = 1,
	IEC = 2,
};

int main(int argc, char **argv)
{
	int help = 0;
	enum e_unit unit = platform_default;
	int option;
	while ((option = getopt(argc, argv, "hsi")) != -1)
	{
		switch (option)
		{
		case 'h':
			help = 1;
			break;
		case 's':
			unit = SI;
			break;
		case 'i':
			unit = IEC;
			break;
		}
	}

	if (argc == 1 || help || strcmp(argv[1], "--help") == 0)
	{
		char *base = basename(argv[0]);
		printf("Usage: %s [OPTIONS] <number(s)...>\n\nOptions:\n-h           Print this help message and exit.\n-s           Use SI units.\n-i           Use IEC units.\n", base);
		exit(0);
	}

#ifdef _WIN32
	unit = unit == platform_default || unit == IEC ? IEC : SI;
#else
	unit = unit == platform_default || unit == SI ? SI : IEC;
#endif

	double bytes_per_kb = unit == SI ? 1000.0 : 1024.0;
	const char *const si_units[] = {"B", "kB", "MB", "GB", "TB"};
	const char *const iec_units[] = {"B", "KiB", "MiB", "GiB", "TiB"};

	for (int i = optind; i < argc; ++i)
	{
		int index = 0;
		char *end;
		double size = strtod(argv[i], &end);
		if (end == argv[i])
		{
			printf("Invalid number: '%s'\n", argv[i]);
			exit(1);
		}
		while (size >= bytes_per_kb && index < 4)
		{
			size /= bytes_per_kb;
			++index;
		}

		if (unit == SI)
		{
			printf("%0.2f %s\n", size, si_units[index]);
		}
		else
		{
			printf("%0.2f %s\n", size, iec_units[index]);
		}
	}
}
