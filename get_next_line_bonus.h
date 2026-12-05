/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mouabous <mouabous@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 15:05:17 by mouabous          #+#    #+#             */
/*   Updated: 2026/11/30 14:12:20 by mouabous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# ifndef MAXFD
#  define MAXFD 1024
# endif

# include <stdlib.h>
# include <unistd.h>

typedef struct s_list
{
	char			*content;
	size_t			from;
	size_t			to;
	struct s_list	*next;
}	t_list;

char	*get_next_line(int fd);
void	ft_append(t_list **head, t_list **tail, t_list *buf);
ssize_t	ft_read(t_list **head, t_list **tail, int fd);
ssize_t	ft_searchline(t_list *head);
size_t	ft_linelen(t_list *head);
void	ft_free(t_list **head);

#endif