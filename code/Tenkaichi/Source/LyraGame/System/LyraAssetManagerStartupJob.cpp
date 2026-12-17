// 版权声明：Epic Games 保留所有权利

// 引入自己的头文件
#include "LyraAssetManagerStartupJob.h"

// 引入日志频道头文件；UE_LOG(LogLyra, ...) 需要（S00 已建）
#include "LyraLogChannels.h"

// 执行任务本体；返回它创建的流式句柄（可能为空）
TSharedPtr<FStreamableHandle> FLyraAssetManagerStartupJob::DoJob() const
{
	// 记下开始时间（性能统计用）
	const double JobStartTime = FPlatformTime::Seconds();

	// 局部句柄：交给 JobFunc 去填
	TSharedPtr<FStreamableHandle> Handle;
	// Display 级日志：任务开始（★ TEXT 字符串不翻译）
	UE_LOG(LogLyra, Display, TEXT("Startup job \"%s\" starting"), *JobName);
	// 调任务函数：★ 第一个实参是 *this（本任务的 const 引用），第二个是 Handle 的引用
	JobFunc(*this, Handle);

	// 如果任务创建了句柄 → 绑更新回调、等它完成、再解绑
	if (Handle.IsValid())
	{
		// 把 Handle 的更新事件绑到本类的 UpdateSubstepProgressFromStreamable
		// ★ CreateRaw(this, &类::函数)：★ 第一个实参是 this（裸指针）
		Handle->BindUpdateDelegate(FStreamableUpdateDelegate::CreateRaw(this, &FLyraAssetManagerStartupJob::UpdateSubstepProgressFromStreamable));
		// 阻塞等到加载完成（0 秒超时 = 一直等；false = 不抛异常）
		Handle->WaitUntilComplete(0.0f, false);
		// 解绑：传一个空的委托
		Handle->BindUpdateDelegate(FStreamableUpdateDelegate());
	}

	// Display 级日志：任务结束 + 耗时（★ %.2f 两位小数）
	UE_LOG(LogLyra, Display, TEXT("Startup job \"%s\" took %.2f seconds to complete"), *JobName, FPlatformTime::Seconds() - JobStartTime);

	// 返回句柄（可能为空）
	return Handle;
}