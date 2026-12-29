#pragma once
#include "pch.h"
#include "NES/Mappers/Nintendo/MMC3.h"

class MMC3_195 : public MMC3
{
protected:
	uint16_t GetChrRamPageSize() override { return 0x400; }
	uint32_t GetChrRamSize() override { return _chrRomSize == 0 ? 0x2000 : 0x1000; }
	uint32_t GetMapperRamSize() override { return 0x1000; }

	void InitMapper() override
	{
		// 在 $5000-$5FFF 映射 4KB 扩展 RAM（兼容 Mapper 195 外星科技与 1MB 改版 ROM）
		SetCpuMemoryMapping(0x5000, 0x5FFF, PrgMemoryType::MapperRam, 0, MemoryAccessType::ReadWrite);
		MMC3::InitMapper();
	}

	void SelectChrPage(uint16_t slot, uint16_t page, ChrMemoryType memoryType = ChrMemoryType::Default) override
	{
		if(_chrRomSize == 0) {
			// 纯 CHR-RAM ROM（如 1MB《吞食天地2》改版）允许访问完整 8KB CHR-RAM
			MMC3::SelectChrPage(slot, page, ChrMemoryType::ChrRam);
		} else {
			if(page <= 0x03) {
				memoryType = ChrMemoryType::ChrRam;
			}
			MMC3::SelectChrPage(slot, page, memoryType);
		}
	}
};
