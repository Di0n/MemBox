#pragma once
#include "../exceptions/process_exceptions.hpp"
#include <expected>

namespace MemBox
{
	class Process
	{
	public:
		~Process();

#ifdef _WIN32
		/// <summary>
		/// Attach to a running process
		/// </summary>
		/// <param name="desiredAccess"></param>
		/// <param name="procId"></param>
		/// <returns></returns>
		static std::expected<Process, Exceptions::MemBoxException> Attach(ulong desiredAccess, ulong procId);

		/// <summary>
		/// Attach to a running process
		/// </summary>
		/// <param name="desiredAccess"></param>
		/// <param name="procName"></param>
		/// <returns></returns>
		static std::expected<Process, Exceptions::MemBoxException> Attach(ulong desiredAccess, const PlatformString& procName);
#else
		/// <summary>
		/// Attach to a running process
		/// </summary>
		/// <param name="procId"></param>
		/// <returns></returns>
		static std::expected<Process, Exceptions::MemBoxException> Attach(ulong procId);

		/// <summary>
		/// Attach to a running process
		/// </summary>
		/// <param name="procName"></param>
		/// <returns></returns>
		static std::expected<Process, Exceptions::MemBoxException> Attach(const PlatformString& procName);
#endif

		/// <summary>
		/// Gets the base address of a module in the attached process
		/// </summary>
		/// <param name="modName"></param>
		/// <returns></returns>
		uintptr_t GetModuleBaseAddress(const PlatformString& modName) const;

		/// <summary>
		/// Get process handle associated with this object
		/// </summary>
		/// <returns></returns>
		void* GetHandle() const noexcept { return handle; }

		/// <summary>
		/// Get pid of attached process
		/// </summary>
		/// <returns></returns>
		ulong GetId() const noexcept { return procId; }
	private:
		void* handle;
		ulong procId;

		Process(ulong desiredAccess, ulong procId);
		Process(ulong desiredAccess, const PlatformString& procName);

		void AttachProcess(ulong desiredAccess = 0);
		static ulong GetProcId(const PlatformString& procName);
	};
}
