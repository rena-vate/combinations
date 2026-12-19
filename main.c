#include <stdio.h>
#include <string.h>

long long C(int k, int n)
{
	if (k < 0 || n < 0 || k > n)
	{
		return 0;
	}

	if (k > n - k)
	{
		k = n - k;
	}

	long long res = 1;

	for (int i = 1; i <= k; i++)
	{
		res = res * (n - i + 1) / i;
	}

	return res;
}

int main()
{
	char alphabet[256];
	int action;

	printf("Введите алфавит из цифр или латинских букв (пустая строка для 0-9): ");

	if (fgets(alphabet, sizeof(alphabet), stdin) == NULL)
	{
		fprintf(stderr, "Ошибка: не удалось прочитать алфавит\n");
		return 1;
	}
	alphabet[strcspn(alphabet, "\n")] = '\0';

	if (alphabet[0] == '\0')
	{
		strcpy(alphabet, "0123456789");
	}

	int n = strlen(alphabet);

	if (n > 60)
	{
		fprintf(stderr, "Ошибка: слишком большой алфавит\n");
		return 1;
	}

	for (int i = 0; i < n; i++)
	{
		for (int j = i + 1; j < n; j++)
		{
			if (alphabet[i] == alphabet[j])
			{
				fprintf(stderr, "Ошибка: повтор символа '%c' в алфавите\n", alphabet[i]);
				return 1;
			}
		}
	}

	printf("1. Поиск номера по сочетанию\n"
		   "2. Поиск сочетания по номеру\n"
		   "Выберите действие: ");

	if (scanf("%d", &action) != 1)
	{
		fprintf(stderr, "Ошибка: необходимо ввести целое число\n");
		return 1;
	}

	if (action == 1)
	{
		char a[256];

		printf("Введите сочетание: ");
		if (scanf("%255s", a) != 1)
		{
			fprintf(stderr, "Ошибка: не введено сочетание\n");
			return 1;
		}

		int k = strlen(a);

		if (k > n)
		{
			fprintf(stderr, "Ошибка: сочетание длиннее алфавита\n");
			return 1;
		}

		for (int i = 0; i < k; i++)
		{
			if (strchr(alphabet, a[i]) == NULL)
			{
				fprintf(stderr, "Ошибка: символ '%c' отсутствует в алфавите\n", a[i]);
				return 1;
			}

			for (int j = 0; j < i; j++)
			{
				if (a[i] == a[j])
				{
					fprintf(stderr, "Ошибка: повтор символа '%c'\n", a[i]);
					return 1;
				}
			}
		}

		long long rank = 0;
		int j = 0;

		for (int i = 0; i < k; i++)
		{
			while (j < n && alphabet[j] != a[i])
			{
				rank += C(k - i - 1, n - j - 1);
				j++;
			}

			if (j == n)
			{
				fprintf(stderr, "Ошибка: нарушен порядок символов в сочетании\n");
				return 1;
			}
			j++;
		}

		printf("Номер: %lld\n", rank);
	}
	else if (action == 2)
	{
		long long rank;
		int k;

		printf("Введите размер сочетания и номер: ");

		if (scanf("%d %lld", &k, &rank) != 2)
		{
			fprintf(stderr, "Ошибка: необходимо ввести два целых числа\n");
			return 1;
		}

		if (k < 1 || k > n)
		{
			fprintf(stderr, "Ошибка: размер сочетания должен быть от 1 до %d\n", n);
			return 1;
		}

		if (rank < 0 || rank >= C(k, n))
		{
			fprintf(stderr, "Ошибка: номер должен быть от 0 до %lld\n", C(k, n) - 1);
			return 1;
		}

		int j = 0;

		for (int i = 0; i < k; i++)
		{
			while (rank >= C(k - i - 1, n - j - 1))
			{
				rank -= C(k - i - 1, n - j - 1);
				j++;
			}

			printf("%c", alphabet[j]);
			j++;
		}

		printf("\n");
	}
	else
	{
		fprintf(stderr, "Ошибка: выберите действие 1 или 2\n");
		return 1;
	}

	return 0;
}