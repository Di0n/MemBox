#pragma once
#include "proc.hpp"
#include <expected>
#include <memory>

namespace MemBox
{
	class ProcessMemory
	{
	public:
		ProcessMemory(const Process& proc) : process(proc) {}
		~ProcessMemory() {}
		/// <summary>
		/// Resolves a dynamic memory address using a base pointer and a list of offsets.
		/// </summary>
		/// <param name="ptr"></param>
		/// <param name="offsets"></param>
		/// <returns>Returns an std::expected with either the address or a system error code.</returns>
		std::expected<uintptr_t, int> FindDynamicAddress(uintptr_t ptr, const std::vector<uint>& offsets);

		/// <summary>
		/// Reads data from a memory address into a buffer.
		/// </summary>
		/// <param name="address">The memory address to read from</param>
		/// <param name="buffer">Pointer to out value</param>
		/// <param name="size">Buffer size</param>
		/// <returns>Returns an std::expected with either the read size or a system error code.</returns>
		std::expected<size_t, int> Read(uintptr_t address, void* buffer, size_t size);

		/// <summary>
		/// Writes data buffer to specified memory address
		/// </summary>
		/// <param name="address"></param>
		/// <param name="source"></param>
		/// <param name="size"></param>
		/// <returns>Returns void on success, otherwise returns system error code.</returns>
		std::expected<void, int> Write(uintptr_t address, const void* source, size_t size);

		/// <summary>
		/// NOPS a memory region
		/// </summary>
		/// <param name="address"></param>
		/// <param name="size"></param>
		/// <returns>Returns void on success, otherwise returns system error code.</returns>
		std::expected<void, int> WriteNOPInstruction(uintptr_t address, size_t size);

		template<typename T>
		/// <summary>
		/// Reads a value of type T from the specified memory address in another process.
		/// </summary>
		/// <typeparam name="T">The type of the value to read from memory.</typeparam>
		/// <param name="address">The memory address to read from.</param>
		/// <param name="val">Reference to a variable where the read value will be stored.</param>
		/// <returns>Returns expected<BytesRead, IntError> with the read size, or a system error code if the read operation fails.</returns>
		std::expected<size_t, int> Read(uintptr_t address, T& val)
		{
			static_assert(std::is_trivially_copyable_v<T>, "T must be trivially copyable");

			return this->Read(address, std::addressof(val), sizeof(T));
		}

		template<typename T>
		/// <summary>
		/// Reads a value of type T from the given memory address.
		/// </summary>
		/// <typeparam name="T">The type of the value to read from memory.</typeparam>
		/// <param name="address">The memory address to read from.</param>
		/// <returns>expected<TValue, IntError> with either the value or a system error code.</returns>
		std::expected<T, int> Read(uintptr_t address)
		{
			static_assert(std::is_trivially_copyable_v<T>, "T must be trivially copyable");

			T val;
			auto res = this->Read(address, val);
			
			if (res) return val;

			return std::unexpected(res.error());
		}
		
		template<typename T>
		/// <summary>
		/// Writes a value of type T to the specified memory address.
		/// </summary>
		/// <typeparam name="T"></typeparam>
		/// <param name="address"></param>
		/// <param name="val"></param>
		/// <returns>Returns void on success, otherwise returns a system error code.</returns>
		std::expected<void, int> Write(uintptr_t address, const T& val)
		{
			static_assert(std::is_trivially_copyable_v<T>, "T must be trivially copyable");

#ifdef _WIN32
			SIZE_T bytesWritten = 0;
			DWORD oldprotect;
			LPVOID addr = reinterpret_cast<LPVOID>(address);
			const auto size = sizeof(T);
			
			VirtualProtectEx(process.GetHandle(), addr, size, PAGE_EXECUTE_READWRITE, &oldprotect);
			BOOL success = WriteProcessMemory(
				process.GetHandle(),
				addr,
				&val,
				size,
				&bytesWritten
			);
			VirtualProtectEx(process.GetHandle(), addr, size, oldprotect, &oldprotect);

			if (!success || bytesWritten != sizeof(T))
			{
				return std::unexpected(static_cast<int>(GetLastError()));
			}

#else

			// Linux implementation todo
			struct iovec local 
			{
				.iov_base = const_cast<T*>(&val),
				.iov_len = sizeof(T)
			};
			struct iovec remote
			{
				.iov_base = reinterpret_cast<void*>(address),
				.iov_len = sizeof(T)
			};

			ssize_t nwritten = process_vm_writev(process.GetId(), &local, 1, &remote, 1, 0);
			if (nwritte == -1 || nwritten != sizeof(T)) {
				return std::unexpected(errno);
			}
		#endif
		}

	private:
		const Process& process;
	};
}

