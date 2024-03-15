/*
** EPITECH PROJECT, 2024
** B-PSU-200-LYN-2-1-minishell1-florian.reynaud
** File description:
** my_count_char_in_str
*/

int my_count_char_in_str(char c, char *str)
{
    int count = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == c)
            count++;
    }
    return count;
}
