#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <windows.h>

// Функция для создания файла.

void sozd_file(char* file_name) {
	char file_name1[50]; // имя файла
	printf("\nВведите имя файла: ");
	do {

		// Ввод имени файла.
		gets_s(file_name1, 50);
		if (strlen(file_name1) >= 20)
			printf("Слишком длинное имя файла. Введите другое имя файла: ");
		if (_stricmp(file_name1, "con") == 0 || _stricmp(file_name1, "prn") == 0 || _stricmp(file_name1, "aux") == 0 || _stricmp(file_name1, "nul") == 0 || file_name1[0] == ' ' || file_name1[0] == NULL)
			printf("Такое имя файла недопустимо. Введите другое имя файла: ");
	} while (strlen(file_name1) >= 20 || _stricmp(file_name1, "con") == 0 || _stricmp(file_name1, "prn") == 0 || _stricmp(file_name1, "aux") == 0 || _stricmp(file_name1, "nul") == 0 || file_name1[0] == ' ' || file_name1[0] == NULL);
	strcpy(file_name, file_name1);
}

// Функция для ввода данных анкеты.

void vvod(int kol_ank, char* file_name) {
	FILE* A;

	/* i - номер строки, j - номер символа введенного слова, k - номер символа проверки на неправильный ввод, f - флаг, fl - флаг в цикле, voz - переменная для возраста,
	rost - переменная для роста, ves - переменная для веса. */
	int i, j, k, f, fl, voz, rost, ves;

	/* fio - массив для ФИО, pol - массив для пола, zzod - массив для знака Зодиака, prof - массив для профессии, pr - массив для проверки на неправильный вввод. */
	char fio[50], pol[50], zzod[50], prof[50], pr[100] = "1234567890!@#$%^&*()_+№;:?-=[]{}\|/',~`<>";

	A = fopen(file_name, "w");
	if (A == NULL) { printf("Ошибка открытия файла"); return; }
	for (i = 0; i < kol_ank; i++) {
		fprintf(A, "%d ", i + 1);
		printf("\nАнкета номер %d:\n", i + 1);
		// Ввод ФИО.
		f = 1;
		do {
			fl = 0;
			printf("ФИО: ");
			gets_s(fio, 50);
			if (strlen(fio) > 20 || fio[0] == ' ' || fio[0] == NULL) fl = 1;
			for (j = 0; j < strlen(fio); j++)
				for (k = 0; k < strlen(pr); k++)
					if (fio[j] == pr[k]) fl = 1;
			if (fl) {
				printf("Некорректный ввод, попробуйте снова.\n");
			}
			else f = 0;
		} while (f);
		fprintf(A, "%s ", fio);

		// Ввод пола.
		f = 1;
		do {
			fl = 0;
			printf("Пол: ");
			gets_s(pol, 50);
			if (strlen(pol) > 1 || pol[0] == ' ' || pol[0] == NULL || pol[0] != 'M' && pol[0] != 'W' && pol[0] != 'М' && pol[0] != 'Ж') fl = 1;
			if (pol[0] == 'M' || pol[0] == 'W' || pol[0] == 'М' || pol[0] == 'Ж') f = 0;
			if (fl) {
				printf("Пол должен вписываться одной буквой(М/Ж или M/W), попробуйте снова.\n");
			}
		} while (f);
		fprintf(A, "%s ", pol);

		// Ввод возраста.
		printf("Возраст: ");
		while (scanf("%d", &voz) != 1 || voz < 18 || voz > 110) {
			while (getchar() != '\n');
			printf("Неверное значение, попробуйте снова: ");
		}
		while (getchar() != '\n');
		fprintf(A, "%d ", voz);

		// Ввод роста.
		printf("Рост: ");
		while (scanf("%d", &rost) != 1 || rost < 50 || rost > 300) {
			while (getchar() != '\n');
			printf("Неверное значение, попробуйте снова: ");
		}
		while (getchar() != '\n');
		fprintf(A, "%d ", rost);

		// Ввод веса.
		printf("Вес: ");
		while (scanf("%d", &ves) != 1 || ves < 20 || ves > 600) {
			while (getchar() != '\n');
			printf("Неверное значение, введите цифру: ");
		}
		while (getchar() != '\n');
		fprintf(A, "%d ", ves);

		// Ввод знака Зодиака.
		f = 1;
		do {
			fl = 0;
			printf("Знак Зодиака: ");
			gets_s(zzod, 50);
			if (strlen(zzod) > 20 || zzod[0] == ' ' || zzod[0] == NULL) fl = 1;
			for (j = 0; j < strlen(zzod); j++) {
				for (k = 0; k < strlen(pr); k++)
					if (zzod[j] == pr[k]) fl = 1;
			}
			if (fl) {
				printf("Некорректный ввод, попробуйте снова.\n");
			}
			else f = 0;
		} while (f);
		fprintf(A, "%s ", zzod);

		// Ввод профессии.
		f = 1;
		do {
			fl = 0;
			printf("Профессия: ");
			gets_s(prof, 50);
			if (strlen(prof) > 20 || prof[0] == ' ' || prof[0] == NULL) fl = 1;
			for (j = 0; j < strlen(prof); j++) {
				for (k = 0; k < strlen(pr); k++)
					if (prof[j] == pr[k]) fl = 1;
			}
			if (fl) {
				printf("Некорректный ввод, попробуйте снова.\n");
			}
			else f = 0;
		} while (f);
		fprintf(A, "%s ", prof);
	}
	fclose(A);
}

// Функция для вывода данных анкеты.

void vivod(char* file_name) {
	FILE* A;

	/* i - номер строки,  voz - переменная для возраста, rost - переменная для роста, ves - переменная для веса. */
	int i, voz, rost, ves;

	/* fio - массив для ФИО, pol - массив для пола, zzod - массив для знака Зодиака, prof - массив для профессии. */
	char fio[50], pol[50], zzod[50], prof[50];

	A = fopen(file_name, "r");
	if (A == NULL) { printf("Ошибка открытия файла"); return; }

	// Вывод всех строк.
	printf("\n%-10s%-10s%-8s%-8s%-6s%-15s%-15s\n", "Ф.И.О.", "Пол", "Возраст", "Рост", "Вес", "Знак Зодиака", "Профессия\n");
	while (fscanf(A, "%d %s %s %d %d %d %s %s ", &i, fio, pol, &voz, &rost, &ves, zzod, prof) != EOF) printf("%-10s%-10s%-8d%-8d%-6d%-15s%-15s\n", fio, pol, voz, rost, ves, zzod, prof);
	fclose(A);
}

// Функция для формирования дополнительной анкеты.

void dopol_ank(char* file_name) {
	FILE* A, * B;

	/* i - номер строки, j - номер символа введенного слова, k - номер символа проверки на неправильный ввод, f - флаг, fl - флаг в цикле, voz - переменная для возраста,
	rost - переменная для роста, ves - переменная для веса. */
	int i, j, k, f, fl, voz, rost, ves;

	/* fio - массив для ФИО, pol - массив для пола, zzod - массив для знака Зодиака, prof - массив для профессии, pr - массив для проверки на неправильный вввод. */
	char fio[50], pol[50], zzod[50], prof[50], pr[100] = "1234567890!@#$%^&*()_+№;:?-=[]{}\|/',~`<>";

	A = fopen(file_name, "r");
	if (A == NULL) { printf("Ошибка открытия файла"); return; }
	B = fopen("izm.txt", "w");
	if (B == NULL) { printf("Ошибка открытия файла"); return; }
	while (fscanf(A, "%d %s %s %d %d %d %s %s ", &i, fio, pol, &voz, &rost, &ves, zzod, prof) != EOF) fprintf(B, "%d %s %s %d %d %d %s %s ", i, fio, pol, voz, rost, ves, zzod, prof);
	fprintf(B, "%d ", i + 1);

	// Ввод ФИО.
	f = 1;
	do {
		fl = 0;
		printf("\nФИО: ");
		gets_s(fio, 50);
		if (strlen(fio) > 20 || fio[0] == ' ' || fio[0] == NULL) fl = 1;
		for (j = 0; j < strlen(fio); j++)
			for (k = 0; k < strlen(pr); k++)
				if (fio[j] == pr[k]) fl = 1;
		if (fl) {
			printf("Некорректный ввод, попробуйте снова.\n");
		}
		else f = 0;
	} while (f);
	fprintf(B, "%s ", fio);

	// Ввод пола.
	f = 1;
	do {
		fl = 0;
		printf("Пол: ");
		gets_s(pol, 50);
		if (strlen(pol) > 1 || pol[0] == ' ' || pol[0] == NULL || pol[0] != 'M' && pol[0] != 'W' && pol[0] != 'М' && pol[0] != 'Ж') fl = 1;
		if (pol[0] == 'M' || pol[0] == 'W' || pol[0] == 'М' || pol[0] == 'Ж') f = 0;
		if (fl) {
			printf("Пол должен вписываться одной буквой(М/Ж или M/W), попробуйте снова.\n");
		}
	} while (f);
	fprintf(B, "%s ", pol);

	// Ввод возраста.
	printf("Возраст: ");
	while (scanf("%d", &voz) != 1 || voz < 18 || voz > 110) {
		while (getchar() != '\n');
		printf("Неверное значение, попробуйте снова: ");
	}
	while (getchar() != '\n');
	fprintf(B, "%d ", voz);

	// Ввод роста.
	printf("Рост: ");
	while (scanf("%d", &rost) != 1 || rost < 50 || rost > 300) {
		while (getchar() != '\n');
		printf("Неверное значение, попробуйте снова: ");
	}
	while (getchar() != '\n');
	fprintf(B, "%d ", rost);

	// Ввод веса.
	printf("Вес: ");
	while (scanf("%d", &ves) != 1 || ves < 20 || ves > 600) {
		while (getchar() != '\n');
		printf("Неверное значение, введите цифру: ");
	}
	while (getchar() != '\n');
	fprintf(B, "%d ", ves);

	// Ввод знака Зодиака.
	f = 1;
	do {
		fl = 0;
		printf("Знак Зодиака: ");
		gets_s(zzod, 50);
		if (strlen(zzod) > 20 || zzod[0] == ' ' || zzod[0] == NULL) fl = 1;
		for (j = 0; j < strlen(zzod); j++) {
			for (k = 0; k < strlen(pr); k++)
				if (zzod[j] == pr[k]) fl = 1;
		}
		if (fl) {
			printf("Некорректный ввод, попробуйте снова.\n");
		}
		else f = 0;
	} while (f);
	fprintf(B, "%s ", zzod);

	// Ввод профессиии.
	f = 1;
	do {
		fl = 0;
		printf("Профессия: ");
		gets_s(prof, 50);
		if (strlen(prof) > 20 || prof[0] == ' ' || prof[0] == NULL) fl = 1;
		for (j = 0; j < strlen(prof); j++) {
			for (k = 0; k < strlen(pr); k++)
				if (prof[j] == pr[k]) fl = 1;
		}
		if (fl) {
			printf("Некорректный ввод, попробуйте снова.\n");
		}
		else f = 0;
	} while (f);
	fprintf(B, "%s ", prof);

	fclose(A);
	fclose(B);
	remove(file_name);
	rename("izm.txt", file_name);
}

// Функция для удаления выбранной пользователем анкеты.

void udal_ank(char* file_name, int nom1) {
	FILE* A, * B;

	/* i - номер строки, j - новый номер строки, voz - переменная для возраста, rost - переменная для роста, ves - переменная для веса. */
	int i, j = 1, voz, rost, ves;

	/* fio - массив для ФИО, pol - массив для пола, zzod - массив для знака Зодиака, prof - массив для профессии, pr - массив для проверки на неправильный вввод. */
	char fio[50], pol[50], zzod[50], prof[50], pr[100] = "1234567890!@#$%^&*()_+№;:?-=[]{}\|/',~`<>";

	A = fopen(file_name, "r");
	if (A == NULL) { printf("Ошибка открытия файла"); return; }
	B = fopen("izm.txt", "w");
	if (B == NULL) { printf("Ошибка открытия файла"); return; }

	// Удаление выбранной строки.
	while (fscanf(A, "%d %s %s %d %d %d %s %s ", &i, fio, pol, &voz, &rost, &ves, zzod, prof) != EOF) {
		if (nom1 != i) {
			fprintf(B, "%d %s %s %d %d %d %s %s ", j, fio, pol, voz, rost, ves, zzod, prof);
			j++;
		}
	}
	fclose(A);
	fclose(B);
	remove(file_name);
	rename("izm.txt", file_name);
}

// Функция для корректировки выбранного поля анкеты.

void korrekt_ank(char* file_name, int nom_ank, int nom_pol) {
	FILE* A, * B;

	/* i - номер строки, j - номер символа введенного слова, k - номер символа проверки на неправильный ввод, f - флаг, fl - флаг в цикле, voz - переменная для возраста,
	rost - переменная для роста, ves - переменная для веса. */
	int i, j, k, f, fl, voz, rost, ves;

	/* fio - массив для ФИО, pol - массив для пола, zzod - массив для знака Зодиака, prof - массив для профессии, pr - массив для проверки на неправильный вввод. */
	char fio[50], pol[50], zzod[50], prof[50], pr[100] = "1234567890!@#$%^&*()_+№;:?-=[]{}\|/',~`<>";

	A = fopen(file_name, "r");
	if (A == NULL) { printf("Ошибка открытия файла"); return; }
	B = fopen("izm.txt", "w");
	if (B == NULL) { printf("Ошибка открытия файла"); return; }
	while (fscanf(A, "%d %s %s %d %d %d %s %s ", &i, fio, pol, &voz, &rost, &ves, zzod, prof) != EOF) {
		if (i == nom_ank) {
			fprintf(B, "%d ", i);
			if (nom_pol == 1) {

				// Корректировка ФИО.
				f = 1;
				do {
					fl = 0;
					printf("\nФИО: ");
					gets_s(fio, 50);
					if (strlen(fio) > 20 || fio[0] == ' ' || fio[0] == NULL) fl = 1;
					for (j = 0; j < strlen(fio); j++)
						for (k = 0; k < strlen(pr); k++)
							if (fio[j] == pr[k]) fl = 1;
					if (fl) {
						printf("Некорректный ввод, попробуйте снова.\n");
					}
					else f = 0;
				} while (f);
				fprintf(B, "%s ", fio);
			}
			else fprintf(B, "%s ", fio);

			if (nom_pol == 2) {

				// Корректировка пола.
				f = 1;
				do {
					fl = 0;
					printf("Пол: ");
					gets_s(pol, 50);
					if (strlen(pol) > 1 || pol[0] == ' ' || pol[0] == NULL || pol[0] != 'M' && pol[0] != 'W' && pol[0] != 'М' && pol[0] != 'Ж') fl = 1;
					if (pol[0] == 'M' || pol[0] == 'W' || pol[0] == 'М' || pol[0] == 'Ж') f = 0;
					if (fl) {
						printf("Пол должен вписываться одной буквой(М/Ж или M/W), попробуйте снова.\n");
					}
				} while (f);
				fprintf(B, "%s ", pol);
			}
			else fprintf(B, "%s ", pol);

			if (nom_pol == 3) {

				// Корректировка возраста.
				printf("Возраст: ");
				while (scanf("%d", &voz) != 1 || voz < 18 || voz > 110) {
					while (getchar() != '\n');
					printf("Неверное значение, попробуйте снова: ");
				}
				while (getchar() != '\n');
				fprintf(B, "%d ", voz);
			}
			else fprintf(B, "%d ", voz);

			if (nom_pol == 4) {

				// Корректировка роста.
				printf("Рост: ");
				while (scanf("%d", &rost) != 1 || rost < 50 || rost > 300) {
					while (getchar() != '\n');
					printf("Неверное значение, попробуйте снова: ");
				}
				while (getchar() != '\n');
				fprintf(B, "%d ", rost);
			}
			else fprintf(B, "%d ", rost);

			if (nom_pol == 5) {

				// Корректировка веса.
				printf("Вес: ");
				while (scanf("%d", &ves) != 1 || ves < 20 || ves > 600) {
					while (getchar() != '\n');
					printf("Неверное значение, введите цифру: ");
				}
				while (getchar() != '\n');
				fprintf(B, "%d ", ves);
			}
			else fprintf(B, "%d ", ves);

			if (nom_pol == 6) {

				// Корректировка знака Зодиака.
				f = 1;
				do {
					fl = 0;
					printf("Знак Зодиака: ");
					gets_s(zzod, 50);
					if (strlen(zzod) > 20 || zzod[0] == ' ' || zzod[0] == NULL) fl = 1;
					for (j = 0; j < strlen(zzod); j++) {
						for (k = 0; k < strlen(pr); k++)
							if (zzod[j] == pr[k]) fl = 1;
					}
					if (fl) {
						printf("Некорректный ввод, попробуйте снова.\n");
					}
					else f = 0;
				} while (f);
				fprintf(B, "%s ", zzod);
			}
			else fprintf(B, "%s ", zzod);

			if (nom_pol == 7) {

				// Корректировка профессии.
				f = 1;
				do {
					fl = 0;
					printf("Профессия: ");
					gets_s(prof, 50);
					if (strlen(prof) > 20 || prof[0] == ' ' || prof[0] == NULL) fl = 1;
					for (j = 0; j < strlen(prof); j++) {
						for (k = 0; k < strlen(pr); k++)
							if (prof[j] == pr[k]) fl = 1;
					}
					if (fl) {
						printf("Некорректный ввод, попробуйте снова.\n");
					}
					else f = 0;
				} while (f);
				fprintf(B, "%s ", prof);
			}
			else fprintf(B, "%s ", prof);
		}
		else fprintf(B, "%d %s %s %d %d %d %s %s ", i, fio, pol, voz, rost, ves, zzod, prof);
	}
	fclose(A);
	fclose(B);
	remove(file_name);
	rename("izm.txt", file_name);
}

// Функция формирования файла для сравнения.

void obr(char* file_name, int vib1, int* flag, int* kol_ank) {
	FILE* A, * B;

	/* i - номер строки, j - номер символа введенного слова, k - номер символа проверки на неправильный ввод, f - флаг, fl - флаг в цикле, rost1 - переменная для сравнения с rost. */
	int i, j, k, f, fl, rost1, ves1, voz1, l = 1, voz, rost, ves, i1;

	/* pol1 - массив пола ддля сравнения с pol, zzod1 - массив знака Зодиака для сравнения с zzod,, zzod2 - массив знака Зодиака для сравнения с zzod,
	zzod3 - массив знака Зодиака для сравнения с zzod, pr - массив для проверки на неправильный вввод. */
	char fio1[50], pol1[50], zzod1[50], prof1[50], pr[100] = "1234567890!@#$%^&*()_+№;:?-=[]{}\|/',~`<>", fio[50], pol[50], zzod[50], prof[50];

	A = fopen(file_name, "r");
	if (A == NULL) { printf("Ошибка открытия файла"); return; }
	B = fopen("izm.txt", "w");
	if (B == NULL) { printf("Ошибка открытия файла"); return; }

	rewind(A);
	if (vib1 == 1) {
		// Ввод ФИО.
		f = 1;
		do {
			fl = 0;
			printf("ФИО: ");
			gets_s(fio1, 50);
			if (strlen(fio1) > 20 || fio1[0] == ' ' || fio1[0] == NULL) fl = 1;
			for (j = 0; j < strlen(fio1); j++)
				for (k = 0; k < strlen(pr); k++)
					if (fio1[j] == pr[k]) fl = 1;
			if (fl) {
				printf("Некорректный ввод, попробуйте снова.\n");
			}
			else f = 0;
		} while (f);
		while (fscanf(A, "%d %s %s %d %d %d %s %s ", &i, fio, pol, &voz, &rost, &ves, zzod, prof) != EOF) {
			if (strcmp(fio, fio1) == 0) {
				fprintf(B, "%d %s %s %d %d %d %s %s ", l, fio, pol, voz, rost, ves, zzod, prof);
				l++;
				*flag = 1;
				(*kol_ank)++;
			}
		}
	}

	if (vib1 == 2) {
		// Ввод пола.
		f = 1;
		do {
			fl = 0;
			printf("Пол: ");
			gets_s(pol1, 50);
			if (strlen(pol1) > 1 || pol1[0] == ' ' || pol1[0] == NULL || pol1[0] != 'M' && pol1[0] != 'W' && pol1[0] != 'М' && pol1[0] != 'Ж') fl = 1;
			if (pol1[0] == 'M' || pol1[0] == 'W' || pol1[0] == 'М' || pol1[0] == 'Ж') f = 0;
			if (fl) {
				printf("Пол должен вписываться одной буквой(М/Ж или M/W), попробуйте снова.\n");
			}
		} while (f);
		while (fscanf(A, "%d %s %s %d %d %d %s %s ", &i, fio, pol, &voz, &rost, &ves, zzod, prof) != EOF) {
			if (strcmp(pol, pol1) == 0) {
				fprintf(B, "%d %s %s %d %d %d %s %s ", l, fio, pol, voz, rost, ves, zzod, prof);
				l++;
				*flag = 1;
				(*kol_ank)++;
			}
		}
	}

	if (vib1 == 3) {
		// Ввод возраста.
		printf("Возраст: ");
		while (scanf("%d", &voz1) != 1 || voz1 < 18 || voz1 > 110) {
			while (getchar() != '\n');
			printf("Неверное значение, попробуйте снова: ");
		}
		while (getchar() != '\n');
		while (fscanf(A, "%d %s %s %d %d %d %s %s ", &i, fio, pol, &voz, &rost, &ves, zzod, prof) != EOF) {
			if (voz >= voz1) {
				fprintf(B, "%d %s %s %d %d %d %s %s ", l, fio, pol, voz, rost, ves, zzod, prof);
				l++;
				*flag = 1;
				(*kol_ank)++;
			}
		}
	}

	if (vib1 == 4) {
		// Ввод роста.
		printf("Рост: ");
		while (scanf("%d", &rost1) != 1 || rost1 < 50 || rost1 > 300) {
			while (getchar() != '\n');
			printf("Неверное значение, попробуйте снова: ");
		}
		while (getchar() != '\n');
		while (fscanf(A, "%d %s %s %d %d %d %s %s ", &i, fio, pol, &voz, &rost, &ves, zzod, prof) != EOF) {
			if (rost >= rost1) {
				fprintf(B, "%d %s %s %d %d %d %s %s ", l, fio, pol, voz, rost, ves, zzod, prof);
				l++;
				*flag = 1;
				(*kol_ank)++;
			}
		}
	}

	if (vib1 == 5) {
		// Ввод веса.
		printf("Вес: ");
		while (scanf("%d", &ves1) != 1 || ves1 < 20 || ves1 > 600) {
			while (getchar() != '\n');
			printf("Неверное значение, введите цифру: ");
		}
		while (getchar() != '\n');
		while (fscanf(A, "%d %s %s %d %d %d %s %s ", &i, fio, pol, &voz, &rost, &ves, zzod, prof) != EOF) {
			if (ves >= ves1) {
				fprintf(B, "%d %s %s %d %d %d %s %s ", l, fio, pol, voz, rost, ves, zzod, prof);
				l++;
				*flag = 1;
				(*kol_ank)++;
			}
		}
	}

	if (vib1 == 6) {
		// Ввод знака Зодиака.
		f = 0;
		do {
			fl = 0;
			printf("Знак Зодиака: ");
			gets_s(zzod1, 50);
			if (strlen(zzod1) > 20 || zzod1[0] == ' ' || zzod1[0] == NULL) fl = 1;
			for (j = 0; j < strlen(zzod1); j++) {
				for (k = 0; k < strlen(pr); k++)
					if (zzod1[j] == pr[k]) fl = 1;
			}
			if (fl) {
				printf("Некорректный ввод, попробуйте снова.\n");
			}
			else f = 0;
		} while (f);
		while (fscanf(A, "%d %s %s %d %d %d %s %s ", &i, fio, pol, &voz, &rost, &ves, zzod, prof) != EOF) {
			if (strcmp(zzod, zzod1) == 0) {
				fprintf(B, "%d %s %s %d %d %d %s %s ", l, fio, pol, voz, rost, ves, zzod, prof);
				l++;
				*flag = 1;
				(*kol_ank)++;
			}
		}
	}

	if (vib1 == 7) {
		// Ввод профессии.
		f = 1;
		do {
			fl = 0;
			printf("Профессия: ");
			gets_s(prof1, 50);
			if (strlen(prof1) > 20 || prof1[0] == ' ' || prof1[0] == NULL) fl = 1;
			for (j = 0; j < strlen(prof1); j++) {
				for (k = 0; k < strlen(pr); k++)
					if (prof1[j] == pr[k]) fl = 1;
			}
			if (fl) {
				printf("Некорректный ввод, попробуйте снова.\n");
			}
			else f = 0;
		} while (f);
		while (fscanf(A, "%d %s %s %d %d %d %s %s ", &i, fio, pol, &voz, &rost, &ves, zzod, prof) != EOF) {
			if (strcmp(prof, prof1) == 0) {
				fprintf(B, "%d %s %s %d %d %d %s %s ", l, fio, pol, voz, rost, ves, zzod, prof);
				l++;
				*flag = 1;
				(*kol_ank)++;
			}
		}
	}
	fclose(A);
	fclose(B);
	remove(file_name);
	rename("izm.txt", file_name);
}

// Функция для ввода имени файла, который пользователь хочет удалить..

void udal_imya_file(char* file_name) {
	FILE* A;
	char file_name1[50]; // имя файла
	int f = 1;
	do {
		printf("\nВведите имя файла: ");
		do {
			// Ввод имени файла.
			gets_s(file_name1, 50);
			if (strlen(file_name1) >= 20)
				printf("Слишком длинное имя файла. Введите другое имя файла: ");
			if (_stricmp(file_name1, "con") == 0 || _stricmp(file_name1, "prn") == 0 || _stricmp(file_name1, "aux") == 0 || _stricmp(file_name1, "nul") == 0 || file_name1[0] == ' ' || file_name1[0] == NULL)
				printf("Такое имя файла недопустимо. Введите другое имя файла: ");
		} while (strlen(file_name1) >= 20 || _stricmp(file_name1, "con") == 0 || _stricmp(file_name1, "prn") == 0 || _stricmp(file_name1, "aux") == 0 || _stricmp(file_name1, "nul") == 0 || file_name1[0] == ' ' || file_name1[0] == NULL);
		if (A = fopen(file_name1, "r")) { f = 0; fclose(A); }
		if (f == 1) printf("Данного файла не существует.");
	} while (f);
	strcpy(file_name, file_name1);
}

// Функция для удаления файла..

void udal_file(char* file_name) {
	remove(file_name);
	printf("\n\nФайл удален!\n\n");
}

// Выбор файла.

void vib_file(char* file_name, void sozd_file(char* file_name), void vvod(int kol_ank, char* file_name), int* kol_ank) {
	FILE* A;
	char file_name1[50]; // имя файла
	int f = 1, fl = 1;
	do {
		printf("\nВведите имя файла: ");
		do {
			// Ввод имени файла.
			gets_s(file_name1, 50);
			if (strlen(file_name1) >= 20)
				printf("Слишком длинное имя файла. Введите другое имя файла: ");
			if (_stricmp(file_name1, "con") == 0 || _stricmp(file_name1, "prn") == 0 || _stricmp(file_name1, "aux") == 0 || _stricmp(file_name1, "nul") == 0 || file_name1[0] == ' ' || file_name1[0] == NULL)
				printf("Такое имя файла недопустимо. Введите другое имя файла: ");
		} while (strlen(file_name1) >= 20 || _stricmp(file_name1, "con") == 0 || _stricmp(file_name1, "prn") == 0 || _stricmp(file_name1, "aux") == 0 || _stricmp(file_name1, "nul") == 0 || file_name1[0] == ' ' || file_name1[0] == NULL);
		if (A = fopen(file_name1, "r")) {
			f = 0;
			fl = 0;
			fclose(A);
			strcpy(file_name, file_name1);
		}
		if (fl == 1) {
			printf("\nФайла не существует!\n");
			sozd_file(file_name);
			printf("\nСколько анкет вы хотите добавить?\nВведите число: ");
			// Ввод колличества анкет.
			while (scanf("%d", &*kol_ank) != 1 || *kol_ank < 0 || *kol_ank > 1000) {
				while (getchar() != '\n');
				printf("Неверное значение, введите значение еще раз: ");
			}
			while (getchar() != '\n');
			vvod(*kol_ank, file_name);
			break;
		}
	} while (f);
}

// Основная функция с основным программным кодом.

int main() {
	setlocale(LC_ALL, "Russian");
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	/* nom - номер выбора в главном меню, vib - номер выбора в дополнительном меню, f1 - флаг, kol_ank - счетчик количества анкет, nom1 - выбор номера строки для удаления,
	nom_ank - выбор номера анкеты, nom_pol - выбор номера поня, f - флаг. */
	int nom, vib, f1 = 1, kol_ank = 0, nom1, nom_ank, nom_pol, flag, vib1, i;

	// имя файла
	char file_name[50];

	printf("\"Бюро знакомств\"\n");
	do {
		printf("\n1. Ввод и корректировка списка.\n2. Вывод списка анкет на экран.\n3. Обработка запроса по списку.\n4. Удалить файл.\n5. Выбор файла.\n6. Выход из системы.\nВыберите номер действия: ");

		// Ввод номера, для выбора действия.
		do {
			scanf("%d", &nom);
			if (nom != 1 && nom != 2 && nom != 3 && nom != 4 && nom != 5 && nom != 6) {
				while (getchar() != '\n');
				printf("Некорректный ввод, введите одно из предложенных чисел: ");
				nom = 0;
			}
			else if (nom == 1 || nom == 5 || nom == 6) f1 = 0;
			else if (f1) {
				while (getchar() != '\n');
				printf("Сначала нужно ввести данные анкет!\nВведите одно из предложенных чисел: ");
				nom = 0;
			}
		} while (nom != 1 && nom != 2 && nom != 3 && nom != 4 && nom != 5 && nom != 6);
		while (getchar() != '\n');
		if (nom == 1 && kol_ank == 0) {
			sozd_file(file_name);
			printf("\nСколько анкет вы хотите добавить?\nВведите число: ");

			// Ввод колличества анкет.
			while (scanf("%d", &kol_ank) != 1 || kol_ank < 0 || kol_ank > 1000) {
				while (getchar() != '\n');
				printf("Неверное значение, введите значение еще раз: ");
			}
			while (getchar() != '\n');
			vvod(kol_ank, file_name);
		}
		else if (nom == 1 && kol_ank > 0)
		{
			do {
				printf("\n1. Ввод отдельной строки списка.\n2. Удаление отдельной строки списка.\n3. Корректировка определенных полей заданной строки списка.\nВыберите номер действия: ");

				// Ввод номера, для выбора действия.
				scanf("%d", &vib);
				if (vib != 1 && vib != 2 && vib != 3) {
					while (getchar() != '\n');
					printf("Некорректный ввод, введите одно из предложенных чисел: ");
					vib = 0;
				}
			} while (vib != 1 && vib != 2 && vib != 3); while (getchar() != '\n');
			if (vib == 1) {
				dopol_ank(file_name);
				kol_ank++;
			}
			if (vib == 2) {
				printf("\nКакую по счету анкету вы хотите удалить?\nВведите число: ");

				// Ввод номера анкеты, для удаления.
				while (scanf("%d", &nom1) != 1 || nom1 < 1 || nom1 > kol_ank) {
					while (getchar() != '\n');
					printf("Неверное значение, введите значение еще раз: ");
				}
				while (getchar() != '\n');
				udal_ank(file_name, nom1);
				kol_ank--;
			}
			if (vib == 3) {
				printf("\nКакую по счету анкету вы хотите корректировать?\nВведите число: ");

				// Ввод номера анкеты для корректировки.
				while (scanf("%d", &nom_ank) != 1 || nom_ank < 1 || nom_ank > kol_ank) {
					while (getchar() != '\n');
					printf("Неверное значение, введите значение еще раз: ");
				} while (getchar() != '\n');
				printf("\nКакое по счету поле вы хотите корректировать?\nВведите число: ");

				// Ввод номера поля для корректировки.
				while (scanf("%d", &nom_pol) != 1 || nom_pol < 1 || nom_pol > 7) {
					while (getchar() != '\n');
					printf("Неверное значение, введите значение еще раз: ");
				} while (getchar() != '\n');
				korrekt_ank(file_name, nom_ank, nom_pol);
			}
		}
		if (nom == 2) vivod(file_name);
		if (nom == 3) {
			kol_ank = 0;
			printf("Выберите параметр для запроса:\n\n1) ФИО.\n2) Пол. \n3) Возраст.\n4) Рост.\n5) Вес.\n6) Знак Зодиака.\n7) Профессия.\n\nВведите параметр: ");
			while (scanf("%d", &vib1) != 1 || vib1 <= 0 || vib1 > 7)
			{
				while (getchar() != '\n');
				printf("Неверное значение, введите значение еще раз: ");
			}
			while (getchar() != '\n');
			flag = 0;
			obr(file_name, vib1, &flag, &kol_ank);
			if (flag == 1) vivod(file_name);
			else printf("\nНет подходящих людей\n");
		}
		if (nom == 4) {
			udal_imya_file(file_name);
			udal_file(file_name);
		}
		if (nom == 5) vib_file(file_name, sozd_file, vvod, &kol_ank);
		if (nom == 6) { printf("\nВыход из программы\n"); }
	} while (nom != 6);
}
