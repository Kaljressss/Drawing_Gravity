#pragma once

#include <thread>
#include <condition_variable>
#include <mutex>
#include <vector>
#include <functional>
#include <queue>

class ThreadPool {
	std::vector<std::thread> threads;
	std::condition_variable cv;
	bool stop = false;
	std::queue<std::function<void()>> tasks;
	std::mutex mtx;
	int completedThreads = 0.f;
	int totalThreads = 0.f;
public:
	ThreadPool(int threadAmt) {
		totalThreads = threadAmt;
		completedThreads = totalThreads;
		for (int i = 0; i < threadAmt; ++i) {
			threads.reserve(threadAmt);
			
			threads.emplace_back([this] {
				while (true) {
					std::function<void()> task;
					{
						std::unique_lock<std::mutex> lock(mtx);

						cv.wait(lock, [this] { return !tasks.empty() || stop; });
						if (tasks.empty() && stop)
							return;

						task = tasks.front();
						tasks.pop();
						
					}
					task();
					{
						std::lock_guard<std::mutex> lock(mtx);
						completedThreads++;
						
					}
					cv.notify_all();
				}

			});
		}
	}
	void AddTask(std::function<void()> task) {
		{
			std::lock_guard<std::mutex> lock(mtx);
			tasks.push(task);
			completedThreads--;
		}
		cv.notify_one();
	}

	void Stop() {
		stop = true;
		cv.notify_all();
		for (std::thread& thread : threads)
			thread.join();
	}
	void FinishThreads() {
		std::unique_lock<std::mutex> lock(mtx);
		cv.wait(lock, [this] { return completedThreads >= totalThreads; });
	}
};