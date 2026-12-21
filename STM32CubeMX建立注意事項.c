# 建立 AzureRTOS 於 Appli
01 為 STM32H7S78-DK 的 Appli 專案配置 Azure RTOS（ThreadX）
02 調整 HAL 時基來源（Timebase Source）
03 調整 記憶體池（Memory Pool）
04 調整 MPU 與 Cache
05 調整 中斷優先級


01 變更 Appli 的 SYS Timebase Source
設定位置：左側選單 System Core → SYS（注意切換到 Appli 分頁）→ Timebase Source。
設定內容：將預設的 SysTick 改為一個基本硬體定時器（例如 TIM6 或 TIM7）。
原因：ThreadX 核心會獨佔 ARM Cortex-M7 的 SysTick 作為系統節拍（OS Tick）。若 HAL 庫繼續共用 SysTick，在執行 HAL_Delay() 或初始化外設超時判斷時會產生衝突或卡死。

02 配置 ThreadX 記憶體池
設定位置：Middleware and Software Packs → X-CUBE-AZRTOS-H7RS（或 THREADX）→ Configuration。
• 設定內容：
	• 開啟 USE_DYNAMIC_MEMORY_ALLOCATION（使用動態記憶體配置）。
	• 設定 TX_APP_MEM_POOL_SIZE（預設通常為 1024 或 4096 Bytes，建議依需求調大至 32KB ~ 64KB 以上，若後續要掛載 FileX / USBX / NetX Duo / TouchGFX 則需更大）。
注意：在 H7S78-DK 上，此記憶體池變數會被配置到 linker script 的 .bss 區段中，若使用 DMA（如 SDMMC、USB、ETH），需確保記憶體池位在 DMA 可存取的 SRAM（AXI SRAM / SRAM1~4），絕對不能放在 DTCM（0x20000000）。
