/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mouabous <mouabous@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 15:07:19 by mouabous          #+#    #+#             */
/*   Updated: 2026/11/29 15:25:27 by mouabous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

void	ft_free(t_list **head)
{
	t_list	*tmp;

	while (*head)
	{
		tmp = (*head)->next;
		free((*head)->content);
		free(*head);
		*head = tmp;
	}
}

static void	ft_copyline(t_list **head, char *line)
{
	size_t	i;
	t_list	*tmp;

	i = 0;
	while (*head)
	{
		if (i > 0 && line[i - 1] == '\n')
			break ;
		tmp = *head;
		while (tmp->from < tmp->to)
		{
			line[i] = tmp->content[tmp->from];
			i++;
			(tmp->from)++;
			if (line[i - 1] == '\n')
				break ;
		}
		if (tmp->from == tmp->to)
		{
			*head = tmp->next;
			free(tmp->content);
			free(tmp);
		}
	}
}

static char	*ft_extract(t_list **head)
{
	char	*line;
	size_t	len;

	len = ft_linelen(*head);
	if (len == 0)
		return (NULL);
	line = malloc(len + 1);
	if (!line)
	{
		ft_free(head);
		return (NULL);
	}
	ft_copyline(head, line);
	line[len] = '\0';
	return (line);
}

static ssize_t	ft_fill(t_list **head, t_list **tail, int fd)
{
	ssize_t	b_read;

	if (ft_searchline(*head) == 1)
		return (1);
	while (67)
	{
		b_read = ft_read(head, tail, fd);
		if (b_read <= 0)
			return (b_read);
		if (ft_searchline(*tail) == 1)
			return (1);
	}
}

char	*get_next_line(int fd)
{
	static t_list	*head[MAXFD];
	char			*line;
	t_list			*tail;

	if (fd < 0 || fd >= MAXFD || BUFFER_SIZE <= 0)
		return (NULL);
	tail = head[fd];
	while (tail && tail->next)
		tail = tail->next;
	if (ft_fill(&head[fd], &tail, fd) < 0)
	{
		ft_free(&head[fd]);
		return (NULL);
	}
	if (!head[fd])
		return (NULL);
	line = ft_extract(&head[fd]);
	if (!head[fd])
		tail = NULL;
	return (line);
}
