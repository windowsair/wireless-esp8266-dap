#ifndef __ELAPHURELINK_PROTOCOL_H__
#define __ELAPHURELINK_PROTOCOL_H__

#include <stdint.h>
#include <stddef.h>

#define EL_LINK_IDENTIFIER 0x8a656c70

#define EL_DAP_VERSION 0x10000 // v1.0.0 support vendor command

#define EL_COMMAND_HANDSHAKE 0x00000000

#define EL_VENDOR_COMMAND_PERFIX        0x88
#define EL_CAPABILITY                   0x0
#define EL_NATIVE_COMMAND_PASSTHROUGH   0x1
#define EL_VENDOR_SCOPE_ENTER           0x2
#define EL_VENDOR_SCOPE_EXIT            0x3
#define EL_FLASHOS_LOAD_ALGORITHM       0x4
#define EL_FLASHOS_EXECUTE_FUNCTION     0x5
#define EL_FLASHOS_ERASE_SECTOR         0x6
#define EL_FLASHOS_PROGRAM_PAGE         0x7
#define EL_OUTSTANDING_CONFIGURE        0x8
#define EL_MAX_COMMAND_TYPE             0x8

#define EL_VENDOR_STATUS_OK             0x0
#define EL_VENDOR_STATUS_FAILED         0x1
#define EL_VENDOR_STATUS_PENDING        0x2
#define EL_MAX_OUTSTANDING_WINDOW       4
#define EL_VENDOR_MAX_FRAME_SIZE        1500

/* FlashOS load algorithm flag */
#define EL_LOAD_ALGORITHM_DESCRIPTION_PRESENT   0x00000080U
#define EL_LOAD_ALGORITHM_LAST_DATA             0x00000040U
#define EL_LOAD_ALGORITHM_FLAGS_RESERVED        0xFFFFFF3FU

/* FlashOS program page flag */
#define EL_PROGRAM_PAGE_LAST_DATA               0x80U
#define EL_PROGRAM_PAGE_FLAGS_RESERVED          0x7FU

/*
 * Feature switches for the vendor command capability bitmap.
 */
#ifndef EL_ENABLE_CAPABILITY
#define EL_ENABLE_CAPABILITY                    1
#endif
#ifndef EL_ENABLE_NATIVE_COMMAND_PASSTHROUGH
#define EL_ENABLE_NATIVE_COMMAND_PASSTHROUGH    1
#endif
#ifndef EL_ENABLE_VENDOR_SCOPE_ENTER
#define EL_ENABLE_VENDOR_SCOPE_ENTER            1
#endif
#ifndef EL_ENABLE_VENDOR_SCOPE_EXIT
#define EL_ENABLE_VENDOR_SCOPE_EXIT             1
#endif
#ifndef EL_ENABLE_FLASHOS_LOAD_ALGORITHM
#define EL_ENABLE_FLASHOS_LOAD_ALGORITHM        1
#endif
#ifndef EL_ENABLE_FLASHOS_EXECUTE_FUNCTION
#define EL_ENABLE_FLASHOS_EXECUTE_FUNCTION      1
#endif
#ifndef EL_ENABLE_FLASHOS_ERASE_SECTOR
#define EL_ENABLE_FLASHOS_ERASE_SECTOR          1
#endif
#ifndef EL_ENABLE_FLASHOS_PROGRAM_PAGE
#define EL_ENABLE_FLASHOS_PROGRAM_PAGE          1
#endif
#ifndef EL_ENABLE_OUTSTANDING_CONFIGURE
#define EL_ENABLE_OUTSTANDING_CONFIGURE         1
#endif

#define EL_CAPABILITY_LIST(X) \
    X(EL_CAPABILITY,                 EL_ENABLE_CAPABILITY) \
    X(EL_NATIVE_COMMAND_PASSTHROUGH, EL_ENABLE_NATIVE_COMMAND_PASSTHROUGH) \
    X(EL_VENDOR_SCOPE_ENTER,         EL_ENABLE_VENDOR_SCOPE_ENTER) \
    X(EL_VENDOR_SCOPE_EXIT,          EL_ENABLE_VENDOR_SCOPE_EXIT) \
    X(EL_FLASHOS_LOAD_ALGORITHM,     EL_ENABLE_FLASHOS_LOAD_ALGORITHM) \
    X(EL_FLASHOS_EXECUTE_FUNCTION,   EL_ENABLE_FLASHOS_EXECUTE_FUNCTION) \
    X(EL_FLASHOS_ERASE_SECTOR,       EL_ENABLE_FLASHOS_ERASE_SECTOR) \
    X(EL_FLASHOS_PROGRAM_PAGE,       EL_ENABLE_FLASHOS_PROGRAM_PAGE) \
    X(EL_OUTSTANDING_CONFIGURE,      EL_ENABLE_OUTSTANDING_CONFIGURE)

#define EL_CAPABILITY_BITMAP_BYTES      2

#if (EL_MAX_COMMAND_TYPE >= (EL_CAPABILITY_BITMAP_BYTES * 8))
#error "EL_CAPABILITY_BITMAP_BYTES is too small for EL_MAX_COMMAND_TYPE"
#endif

/* Max length is u32 for 4byte. */
#if (EL_CAPABILITY_BITMAP_BYTES < 1) || (EL_CAPABILITY_BITMAP_BYTES > 4)
#error "EL_CAPABILITY_BITMAP_BYTES must be in the range 1..4"
#endif

/* bslbf bitmap for little endian */
#define EL_CAPABILITY_BIT(command, enabled) \
    ((enabled) ? (((uint32_t)0x80U >> ((command) & 0x07U)) \
                  << (((command) >> 3) * 8)) : 0U)

#define EL_CAPABILITY_BIT_OR(command, enabled) \
    | EL_CAPABILITY_BIT(command, enabled)

#define EL_CAPABILITY_BITMAP_VALUE \
    (0U EL_CAPABILITY_LIST(EL_CAPABILITY_BIT_OR))

/* Get bitmap byte from u32 */
#define EL_CAPABILITY_BITMAP_BYTE(n) \
    ((uint8_t)(EL_CAPABILITY_BITMAP_VALUE >> (8 * (n))))

#if EL_CAPABILITY_BITMAP_BYTES == 1
#define EL_CAPABILITY_BITMAP_BYTES_INIT \
    EL_CAPABILITY_BITMAP_BYTE(0)
#elif EL_CAPABILITY_BITMAP_BYTES == 2
#define EL_CAPABILITY_BITMAP_BYTES_INIT \
    EL_CAPABILITY_BITMAP_BYTE(0), EL_CAPABILITY_BITMAP_BYTE(1)
#elif EL_CAPABILITY_BITMAP_BYTES == 3
#define EL_CAPABILITY_BITMAP_BYTES_INIT \
    EL_CAPABILITY_BITMAP_BYTE(0), EL_CAPABILITY_BITMAP_BYTE(1), \
    EL_CAPABILITY_BITMAP_BYTE(2)
#else
#define EL_CAPABILITY_BITMAP_BYTES_INIT \
    EL_CAPABILITY_BITMAP_BYTE(0), EL_CAPABILITY_BITMAP_BYTE(1), \
    EL_CAPABILITY_BITMAP_BYTE(2), EL_CAPABILITY_BITMAP_BYTE(3)
#endif

typedef struct
{
    uint32_t el_link_identifier;
    uint32_t command;
    uint32_t el_proxy_version;
} __attribute__((packed)) el_request_handshake_t;


typedef struct
{
    uint32_t el_link_identifier;
    uint32_t command;
    uint32_t el_dap_version;
} __attribute__((packed)) el_response_handshake_t;

typedef struct el_flash_algorithm_info
{
    /* Algorithm load addr */
    uint32_t algorithm_addr;
    /* Register Addr */
    uint32_t break_pointer_addr;
    uint32_t stack_pointer_addr;
    uint32_t static_base_addr;
    /* Function Addr */
    uint32_t program_page_addr;
    uint32_t blank_check_addr;
    uint32_t erase_sector_addr;
    /* Flash data buffer addr */
    uint32_t ram_buffer_addr;
    /* Content of Erased Memory */
    uint8_t val_empty;
    uint8_t reserved[3];
    uint8_t algorithm_data[0];
} __attribute__((packed)) el_flash_algorithm_info_t;

/**
 * @brief elahpureLink Proxy handshake phase process
 *
 * @param fd socket fd
 * @param buffer packet buffer
 * @param len packet length
 * @return 0 on Success, other on failed.
 */
int el_handshake_process(int fd, void* buffer, size_t len);


/**
 * @brief Process dap data and send to socket
 *
 * @param buffer dap data buffer
 * @param len dap data length
 */
void el_dap_data_process(void* buffer, size_t len);


uint32_t el_vendor_command(const uint8_t *request, uint8_t *response);

int el_dap_work(uint8_t* base, size_t len);

void el_process_buffer_malloc();
void el_process_buffer_free();

#endif