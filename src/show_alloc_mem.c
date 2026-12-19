#include "../ft_printf/ft_printf.h"
#include "../inc/malloc.h"

static size_t print_zone(t_zone *zone)
{
	t_block	*block;
	size_t	total;

	total = 0;
	block = zone->blocks;
	while (block)
	{
		if (!block->is_free)
		{
			ft_printf("%p - %p : %zu bytes\n",
				(void *)((char *)block + BLOCK_HDR),
				(void *)((char *)block + BLOCK_HDR + block->requested_size),
				block->requested_size);
			total += block->requested_size;
		}
		block = block->next;
	}
	return (total);
}

static int next_zone_index(t_zone **zones)
{
	int		best;
	int		i;

	best = -1;
	i = 0;
	while (i < 3)
	{
		if (zones[i] && (best < 0
				|| (uintptr_t)zones[i] < (uintptr_t)zones[best]))
			best = i;
		i++;
	}
	return (best);
}

void show_alloc_mem(void)
{
	char	*names[3];
	size_t	total;
	t_zone	*zones[3];
	int		best;

	pthread_mutex_lock(&g_lock);
	zones[0] = heap.tiny;
	zones[1] = heap.small;
	zones[2] = heap.large;
	names[0] = "TINY";
	names[1] = "SMALL";
	names[2] = "LARGE";
	total = 0;
	best = next_zone_index(zones);
	while (best >= 0)
	{
		ft_printf("%s : %p\n", names[best], (void *)zones[best]);
		total += print_zone(zones[best]);
		zones[best] = zones[best]->next;
		best = next_zone_index(zones);
	}
	ft_printf("Total : %zu bytes\n", total);
	pthread_mutex_unlock(&g_lock);
}
