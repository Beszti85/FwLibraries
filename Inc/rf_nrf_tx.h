/*
 * rf_nrf_tx.h
 *
 * Hardware independent NRF transmitter application layer.
 * Packs user data into a fixed size frame (seq, len, payload, crc8) and
 * drives a small send state machine through a hardware abstraction (RF_NRF_TxHal_t).
 */

#ifndef RF_NRF_TX_H_
#define RF_NRF_TX_H_

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#define RF_NRF_FRAME_SIZE        32u  // On-air payload size (fixed)
#define RF_NRF_FRAME_HDR_SIZE    2u   // seq + len
#define RF_NRF_FRAME_CRC_SIZE    1u
#define RF_NRF_MAX_USER_DATA     (RF_NRF_FRAME_SIZE - RF_NRF_FRAME_HDR_SIZE - RF_NRF_FRAME_CRC_SIZE)

typedef enum
{
  RF_NRF_OK = 0,
  RF_NRF_BUSY,
  RF_NRF_INVALID_PARAM,
  RF_NRF_HW_ERROR,
  RF_NRF_CRC_ERROR,
  RF_NRF_NO_DATA
} RF_NRF_Result_e;

typedef enum
{
  RF_NRF_TX_PENDING = 0,  // Packet still in the TX FIFO
  RF_NRF_TX_DONE,         // Packet sent (and acknowledged, if enabled)
  RF_NRF_TX_FAILED        // Max retransmit reached
} RF_NRF_TxHwStatus_e;

typedef enum
{
  RF_NRF_TX_STATE_IDLE = 0,
  RF_NRF_TX_STATE_SENDING
} RF_NRF_TxState_e;

// Hardware access functions, provided by the hardware dependent layer
typedef struct
{
  void* Ctx;                                                           // Passed as first argument to every function
  bool (*LoadPacket)( void* ctx, const uint8_t* data, uint8_t len );   // Write frame into the TX FIFO, start sending
  RF_NRF_TxHwStatus_e (*GetStatus)( void* ctx );                       // Poll the transmission result (clears the flags)
  uint32_t (*GetTickMs)( void );
} RF_NRF_TxHal_t;

typedef void (*RF_NRF_TxDoneCb_t)( bool success, uint8_t seq );

typedef struct
{
  RF_NRF_TxHal_t     Hal;
  RF_NRF_TxDoneCb_t  DoneCb;          // Optional
  uint32_t           TimeoutMs;
  uint32_t           StartTick;
  RF_NRF_TxState_e   State;
  uint8_t            Seq;             // Sequence number of the last frame
  uint8_t            Frame[RF_NRF_FRAME_SIZE];
  uint32_t           SentCount;
  uint32_t           FailedCount;
} RF_NRF_Tx_t;

uint8_t RF_NRF_Crc8( const uint8_t* data, uint8_t len );
void RF_NRF_Tx_Init( RF_NRF_Tx_t* ptrTx, const RF_NRF_TxHal_t* ptrHal, uint32_t timeoutMs, RF_NRF_TxDoneCb_t doneCb );
RF_NRF_Result_e RF_NRF_Tx_Send( RF_NRF_Tx_t* ptrTx, const uint8_t* data, uint8_t len );
void RF_NRF_Tx_Process( RF_NRF_Tx_t* ptrTx );
bool RF_NRF_Tx_IsBusy( const RF_NRF_Tx_t* ptrTx );

#ifdef __cplusplus
}
#endif

#endif /* RF_NRF_TX_H_ */
