// Deliberately flawed code for a SonarQube and GHAS comparison. Do not reuse.
// Every function below contains one planted flaw.
#include <cstdio>
#include <cstring>

static const int NAME_BUFFER_SIZE = 16;
static const int LINE_BUFFER_SIZE = 128;

// Flaw 1: buffer overflow from command line input
static int CopyName(const char* name)
{
	char name_buffer[NAME_BUFFER_SIZE] = "";
	strcpy(name_buffer, name);
	printf("Name: %s\n", name_buffer);
	return 0;
}

// Flaw 2: user-controlled format string
static int PrintMessage(const char* message)
{
	return printf(message);
}

// Flaw 3: file is never closed
static int ReadFirstLine(const char* file_name)
{
	FILE* file = fopen(file_name, "r");
	if (file == NULL)
	{
		return 1;
	}

	char line_buffer[LINE_BUFFER_SIZE] = "";
	if (fgets(line_buffer, sizeof(line_buffer), file) == NULL)
	{
		return 2;
	}
	printf("First line: %s\n", line_buffer);
	return 0;
}

// Flaw 4: use after free
static int UseAfterFree()
{
	int* value = new int(1);
	delete value;
	return *value;
}

// Flaw 5: variable is only set when validation fails
static int SendDigits(const char* digits)
{
	bool is_failed;
	if (strlen(digits) >= NAME_BUFFER_SIZE)
	{
		is_failed = true;
	}

	if (is_failed)
	{
		return 1;
	}
	return 0;
}

int main(int argc, char** argv)
{
	const int REQUIRED_ARGUMENT_COUNT = 4;
	if (argc < REQUIRED_ARGUMENT_COUNT)
	{
		return 1;
	}

	int result = CopyName(argv[1]);
	result += PrintMessage(argv[2]);
	result += ReadFirstLine(argv[3]);
	result += UseAfterFree();
	result += SendDigits(argv[1]);
	return result;
}
