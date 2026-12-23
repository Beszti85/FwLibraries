/*
 * rf_nrf_rx.h
 *
 * Hardware independent NRF receiver application layer.
 * Fetches fixed size frames through a hardware abstraction (RF_NRF_RxHal_t),
 * validates them (length + crc8) and hands the user data to a callback.
 */

#ifndef RF_NRF_RX_H_
#define RF_NRF_RX_H_

#include <stdint.h>
#include <stdbool.h>
#include "rf_nrf_tx.h"   // Shared frame definition, result codes and crc

#ifdef __cplusplus
extern "C" {
#endif

// Hardware access functions, provided by the hardware dependent layer
typedef struct
{
  void* Ctx;                                         // Passed as first argument to every function
  bool (*ReadPacket)( void* ctx, uint8_t* data );    // Copy one RF_NRF_FRAME_SIZE frame, false if the RX FIFO is empty
} RF_NRF_RxHal_t;

// seq: frame sequence number, lostFrames: frames missed since the previous valid frame
typedef void (*RF_NRF_RxCb_t)( const uint8_t* data, uint8_t len, uint8_t seq, uint8_t lostFrames );

typedef struct
{
  RF_NRF_RxHal_t  Hal;
  RF_NRF_RxCb_t   RxCb;
  uint8_t         LastSeq;
  bool            SeqValid;
  uint32_t        ReceivedCount;
  uint32_t        ErrorCount;     // Frames dropped because of bad length or crc
  uint32_t        LostCount;
} RF_NRF_Rx_t;

void RF_NRF_Rx_Init( RF_NRF_Rx_t* ptrRx, const RF_NRF_RxHal_t* ptrHal, RF_NRF_RxCb_t rxCb );
RF_NRF_Result_e RF_NRF_Rx_ParseFrame( const uint8_t* frame, uint8_t* seq, const uint8_t** data, uint8_t* len );
void RF_NRF_Rx_Process( RF_NRF_Rx_t* ptrRx );

#ifdef __cplusplus
}
#endif

#endif /* RF_NRF_RX_H_ */
