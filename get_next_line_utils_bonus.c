/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mouabous <mouabous@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 15:07:29 by mouabous          #+#    #+#             */
/*   Updated: 2026/11/28 12:44:44 by mouabous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

void	ft_append(t_list **head, t_list **tail, t_list *buf)
{
	if (!*head)
		*head = buf;
	else
		(*tail)->next = buf;
	*tail = buf;
}

ssize_t	ft_read(t_list **head, t_list **tail, int fd)
{
	ssize_t	b_read;
	t_list	*buf;

	buf = malloc(sizeof(t_list));
	if (!buf)
		return (-1);
	buf->content = malloc((size_t)(BUFFER_SIZE + 1));
	if (!buf->content)
	{
		free(buf);
		return (-1);
	}
	b_read = read(fd, buf->content, BUFFER_SIZE);
	if (b_read <= 0)
	{
		free(buf->content);
		free(buf);
		return (b_read);
	}
	buf->content[b_read] = '\0';
	buf->from = 0;
	buf->to = b_read;
	buf->next = NULL;
	ft_append(head, tail, buf);
	return (b_read);
}

ssize_t	ft_searchline(t_list *head)
{
	size_t	i;

	while (head)
	{
		i = head->from;
		while (i < head->to)
		{
			if (head->content[i] == '\n')
				return (1);
			i++;
		}
		head = head->next;
	}
	return (0);
}

size_t	ft_linelen(t_list *head)
{
	size_t	len;
	size_t	i;

	len = 0;
	while (head)
	{
		i = head->from;
		while (i < head->to)
		{
			if (head->content[i] == '\n')
				return (len + 1);
			i++;
			len++;
		}
		head = head->next;
	}
	return (len);
}
