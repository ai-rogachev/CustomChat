#pragma once

#include <mutex>
#include <list>

template<typename T>
class ThreadsafeList
{
	struct node
	{
		std::mutex mutex;
		std::shared_ptr<T>	data;
		std::unique_ptr<node> next;

		node() : 
			next() 
		{}

		node(T const& value) :
			data(std::make_shared<T>(value))
		{}
	};
	node head;
public:
	ThreadsafeList() {}

	~ThreadsafeList()
	{
		remove_if([](node const&) {return true; });
	}
	ThreadsafeList(ThreadsafeList const& other) = delete;
	ThreadsafeList& operator=(ThreadsafeList const& other) = delete;

	void push_front(T const& value)
	{
		std::unique_ptr<node> new_node(new node(value));
		std::unique_lock<std::mutex> lock(head.mutex);
		new_node->next = std::move(head.next);
		head.next = std::move(new_node);
	}

	template<typename Predicate>
	std::shared_ptr<T> find_first_if(Predicate pred)
	{
		node* current = &head;
		std::unique_lock<std::mutex> lk(head.mutex);
		while (node* const next = current->next.get())
		{
			std::unique_lock<std::mutex> next_lk(next->mutex);
			lk.unlock();
			if (pred(*next->data))
			{
				return next->data;
			}
			current = next;
			lk = std::move(next_lk);
		}
		return std::shared_ptr<T>();
	}

	template<typename Predicate>
	bool contain(Predicate pred)
	{
		node* current = &head;
		std::unique_lock<std::mutex> lk(head.mutex);
		while (node* const next = current->next.get())
		{
			std::unique_lock<std::mutex> next_lk(next->mutex);
			lk.unlock();
			if (pred(*next->data))
			{
				return true;
			}
			current = next;
			lk = std::move(next_lk);
		}
		return false;
	}

	template<typename Predicate>
	void remove_if(Predicate pred)
	{
		node* current = &head;
		std::unique_lock<std::mutex> lk(head.mutex);
		while (node* const next = current->next.get())
		{
			std::unique_lock<std::mutex> next_lk(next->mutex);
			if (pred(*next->data))
			{
				std::unique_ptr<node> old_next = std::move(current->next);
				current->next = std::move(next->next);
				next_lk.unlock();
			}
			else
			{
				lk.unlock();
				current = next;
				lk = std::move(next_lk);
			}
		}
	}
};