#include "components/elaphureLink/elaphureLink_protocol.h"
#include "components/DAP/include/swd_host.h"

#include "main/DAP_handle.h"

#include "lwip/err.h"
#include "lwip/sockets.h"
#include "lwip/sys.h"
#include <lwip/netdb.h>

extern int kRestartDAPHandle;
extern int kSock;
extern int usbip_network_send(int s, const void *dataptr, size_t size, int flags);

extern void malloc_dap_ringbuf();
extern void free_dap_ringbuf();

extern uint32_t DAP_ExecuteCommand(const uint8_t *request, uint8_t *response);

/* Validate the capability table at compile time. */
#define EL_CAPABILITY_STATIC_ASSERT(command, enabled) \
    _Static_assert((command) <= EL_MAX_COMMAND_TYPE, \
                   "capability entry " #command " is out of bitmap range"); \
    _Static_assert((enabled) == 0 || (enabled) == 1, \
                   "capability switch " #enabled " must be 0 or 1");
EL_CAPABILITY_LIST(EL_CAPABILITY_STATIC_ASSERT)
#undef EL_CAPABILITY_STATIC_ASSERT

struct el_context {
    struct el_flash_algorithm_info flash_info;
    uint32_t pending_addr;
    uint32_t next_algorithm_addr;
    uint32_t program_received;
    uint16_t outstanding_window;
    bool algorithm_loading;
    bool algorithm_loaded;
    bool scope_failed;
    bool is_in_scope;
};

static struct el_context k_el_context;
uint8_t *el_process_buffer = NULL;

void el_process_buffer_malloc() {
    if (el_process_buffer != NULL)
        return;

    free_dap_ringbuf();

    el_process_buffer = malloc(1500);
}

void el_process_buffer_free() {
    if (el_process_buffer != NULL) {
        free(el_process_buffer);
        el_process_buffer = NULL;
    }
}

int el_handshake_process(int fd, void *buffer, size_t len) {
    if (len != sizeof(el_request_handshake_t)) {
        return -1;
    }

    el_request_handshake_t *req = (el_request_handshake_t*)buffer;

    if (ntohl(req->el_link_identifier) != EL_LINK_IDENTIFIER) {
        return -1;
    }

    if (ntohl(req->command) != EL_COMMAND_HANDSHAKE) {
        return -1;
    }

    el_response_handshake_t res;
    res.el_link_identifier = htonl(EL_LINK_IDENTIFIER);
    res.command = htonl(EL_COMMAND_HANDSHAKE);
    res.el_dap_version = htonl(EL_DAP_VERSION);

    usbip_network_send(fd, &res, sizeof(el_response_handshake_t), 0);

    return 0;
}

void el_dap_data_process(void *buffer, size_t len) {
    int res = DAP_ExecuteCommand(buffer, (uint8_t *)el_process_buffer);
    res &= 0xFFFF;

    usbip_network_send(kSock, el_process_buffer, res, 0);
}

static inline int recv_all(int fd, uint8_t *buf, size_t size, int flag)
{
    const size_t total = size;
    int ret;

    if (size == 0)
        return 0;

    do {
        ret = recv(fd, buf, size, flag);
        if (ret <= 0)
            return ret;

        buf += ret;
        size -= ret;
    } while (size);

    return total;
}

static int el_vendor_command_pre_process(uint8_t *base, int recved_len)
{
    int offset = 0;
    int payload_len, remain_len, packet_len;
    int ret;

    while (recved_len - offset >= 4) {
        payload_len = ((int)base[offset + 2] << 8) | base[offset + 3];
        if (payload_len > EL_VENDOR_MAX_FRAME_SIZE - 4)
            return -1;
        packet_len = 4 + payload_len;

        if (offset + packet_len > recved_len)
            break;

        el_dap_data_process(base + offset, packet_len);
        offset += packet_len;
    }

    // already process done
    remain_len = recved_len - offset;
    if (remain_len == 0)
        return 1;

    memmove(base, base + offset, remain_len);
    if (remain_len < 4) {
        ret = recv_all(kSock, base + remain_len, 4 - remain_len, 0);
        if (ret <= 0)
            return ret;
        offset = 4;
        remain_len = 0;
    } else {
        offset = remain_len;
        remain_len -= 4;
    }

    payload_len = ((int)base[2] << 8) | base[3];
    if (payload_len > EL_VENDOR_MAX_FRAME_SIZE - 4)
        return -1;
    if (payload_len - remain_len > 0) {
        ret = recv_all(kSock, base + offset, payload_len - remain_len, 0);
        if (ret <= 0)
            return ret;
    }

    el_dap_data_process(base, 4 + payload_len);

    return 1;
}

int el_dap_work(uint8_t *base, size_t len)
{
    uint16_t payload_len;
    uint8_t *data;
    int sz, ret;

    memset(&k_el_context, 0, sizeof(struct el_context));

    // read command code and protocol version
    data = base + 4;
    sz = 8;
    do {
        ret = recv(kSock, data, sz, 0);
        if (ret <= 0)
            return ret;
        sz -= ret;
        data += ret;
    } while (sz > 0);

    ret = el_handshake_process(kSock, base, 12);
    if (ret)
        return ret;

    kRestartDAPHandle = DELETE_HANDLE;
    el_process_buffer_malloc();
    // data process
    while(1) {
        ret = recv(kSock, base, len, 0);
        if (ret <= 0)
            return ret;

        if (*base == EL_VENDOR_COMMAND_PERFIX) {
            ret = el_vendor_command_pre_process(base, ret);
            if (ret <= 0)
                return ret;
        } else {
            el_dap_data_process(base, ret);
        }

        if (k_el_context.is_in_scope) {
            do {
                ret = recv_all(kSock, base, 4, 0);
                if (ret <= 0)
                    return ret;
                payload_len = ((uint16_t)base[2] << 8) | base[3];
                if (payload_len > EL_VENDOR_MAX_FRAME_SIZE - 4)
                    return -1;

                if (payload_len > 0) {
                    ret = recv_all(kSock, base + 4, payload_len, 0);
                    if (ret <= 0)
                        return ret;
                }
                el_dap_data_process(base, 4 + payload_len);
            } while (k_el_context.is_in_scope);
        }
    }

    return 0;
}

uint32_t el_native_command_passthrough(const uint8_t *request, uint8_t *response)
{
    int ret;

    request += 2; // skip header (length field)

    ret = DAP_ExecuteCommand(request, response + 3);
    ret &= 0xFFFF;

    response[0] = 0x00; // status
    response[1] = (ret >> 8) & 0xFF;
    response[2] = ret & 0xFF;

    return ret + 4; // header + payload
}

static inline bool el_payload_length(const uint8_t *request, uint16_t expected)
{
    return ((uint16_t)request[0] << 8 | request[1]) == expected;
}

static uint32_t el_make_response(uint8_t *response, uint8_t status, uint8_t type)
{
    const bool has_echo = type >= EL_FLASHOS_LOAD_ALGORITHM && type <= EL_OUTSTANDING_CONFIGURE;

    response[0] = status;
    response[1] = 0;
    response[2] = has_echo ? 1 : 0;
    if (has_echo) {
        response[3] = type;
        return 5;
    }

    return 4;
}

static const uint8_t k_capability_response[] = {
    EL_VENDOR_STATUS_OK, 0,
    (uint8_t)(1U + EL_CAPABILITY_BITMAP_BYTES), 0,
    EL_CAPABILITY_BITMAP_BYTES_INIT
};

static uint32_t el_capability(const uint8_t *request, uint8_t *response)
{
    if (!el_payload_length(request, 1) || request[2] != 0)
        return el_make_response(response, EL_VENDOR_STATUS_FAILED, EL_CAPABILITY);

    memcpy(response, k_capability_response, sizeof(k_capability_response));

    return sizeof(k_capability_response) + 1U;
}

static uint32_t el_outstanding_configure(const uint8_t *request, uint8_t *response)
{
    uint16_t requested, granted;

    if (!k_el_context.is_in_scope || !el_payload_length(request, 2))
        return el_make_response(response, EL_VENDOR_STATUS_FAILED, EL_OUTSTANDING_CONFIGURE);

    requested = (uint16_t)request[2] | ((uint16_t)request[3] << 8);
    if (requested == 0) {
        granted = k_el_context.outstanding_window;
    } else if (requested > EL_MAX_OUTSTANDING_WINDOW) {
        granted = EL_MAX_OUTSTANDING_WINDOW;
    } else {
        granted = requested;
    }

    response[0] = EL_VENDOR_STATUS_OK;
    response[1] = 0;
    response[2] = 5;
    response[3] = EL_OUTSTANDING_CONFIGURE;
    response[4] = granted & 0xff;
    response[5] = granted >> 8;
    response[6] = EL_MAX_OUTSTANDING_WINDOW & 0xff;
    response[7] = EL_MAX_OUTSTANDING_WINDOW >> 8;

    if (requested != 0)
        k_el_context.outstanding_window = granted;

    return 9;
}

#define READ_WORD(target, x)  { \
    target = (x[0] | (x[1] << 8) | (x[2] << 16) | (x[3] << 24)); \
    x += 4; \
}

#define READ_HALFWORD(target, x) { \
    target = (x[0] | (x[1] << 8)); \
    x += 2; \
}

static uint32_t el_execute_function(const uint8_t *request, uint8_t *response)
{
    program_syscall_t p = { 0 };
    uint32_t r0, r1, r2, r3;
    uint32_t pc, sb, sp, lr;
    uint8_t is_success;

    if (!k_el_context.algorithm_loaded || !el_payload_length(request, 32))
        return el_make_response(response, EL_VENDOR_STATUS_FAILED, EL_FLASHOS_EXECUTE_FUNCTION);

    request += 2; // skip length

    READ_WORD(r0, request);
    READ_WORD(r1, request);
    READ_WORD(r2, request);
    READ_WORD(r3, request);
    READ_WORD(pc, request);
    READ_WORD(sb, request);
    READ_WORD(sp, request);
    READ_WORD(lr, request);

    p.breakpoint = lr;
    p.stack_pointer = sp;
    p.static_base = sb;

    swdhost_dap_state_reset();
    is_success = swd_flash_syscall_exec(&p, pc, r0, r1, r2, r3, FLASHALGO_RETURN_BOOL);

    return el_make_response(response,
                            is_success ? EL_VENDOR_STATUS_OK : EL_VENDOR_STATUS_FAILED,
                            EL_FLASHOS_EXECUTE_FUNCTION);
}

static uint32_t el_program_page(const uint8_t *request, uint8_t *response)
{
    const el_flash_algorithm_info_t *info = &k_el_context.flash_info;
    program_syscall_t p = { 0 };
    uint32_t addr, flash_size, total_size;
    uint16_t length;
    uint8_t last_program_data_indicator, ret;
    bool is_last;

    if (!k_el_context.algorithm_loaded)
        goto fail;

    READ_HALFWORD(length, request);
    length = ntohs(length);
    if (length < 1)
        goto fail;

    last_program_data_indicator = *request++;
    length--;
    if ((last_program_data_indicator & EL_PROGRAM_PAGE_FLAGS_RESERVED) != 0)
        goto fail;
    is_last = (last_program_data_indicator & EL_PROGRAM_PAGE_LAST_DATA) != 0;

    if (is_last) {
        if (length < 8)
            goto fail;
        READ_WORD(addr, request);
        READ_WORD(flash_size, request);
        length -= 8;
    } else {
        addr = 0;
        flash_size = 0;
    }

    total_size = k_el_context.program_received + length;
    if (total_size > UINT32_MAX)
        goto fail;

    /* The host may send a whole page while flash_size is the valid length. */
    if (is_last && total_size < flash_size)
        goto fail;

    if (length) {
        ret = swd_write_memory(k_el_context.pending_addr, (uint8_t *)request, (uint32_t)length);
        if (!ret)
            goto fail;
    }

    if (!is_last) {
        k_el_context.pending_addr += length;
        k_el_context.program_received = total_size;
        return el_make_response(response, EL_VENDOR_STATUS_OK, EL_FLASHOS_PROGRAM_PAGE);
    }

    p.static_base = info->static_base_addr;
    p.breakpoint = info->break_pointer_addr;
    p.stack_pointer = info->stack_pointer_addr;

    ret = swd_flash_syscall_exec(&p,
                                 info->program_page_addr,
                                 addr,
                                 flash_size,
                                 info->ram_buffer_addr,
                                 0, FLASHALGO_RETURN_BOOL);
    if (!ret)
        goto fail;

    k_el_context.pending_addr = info->ram_buffer_addr;
    k_el_context.program_received = 0;

    return el_make_response(response, EL_VENDOR_STATUS_OK, EL_FLASHOS_PROGRAM_PAGE);

fail:
    k_el_context.pending_addr = info->ram_buffer_addr;
    k_el_context.program_received = 0;
    return el_make_response(response, EL_VENDOR_STATUS_FAILED, EL_FLASHOS_PROGRAM_PAGE);
}

static uint32_t el_load_algorithm(const uint8_t *request, uint8_t *response)
{
    el_flash_algorithm_info_t *info = &k_el_context.flash_info;
    uint32_t flags = 0, algorithm_addr = 0;
    uint16_t length;
    bool has_description, is_last;

    READ_HALFWORD(length, request);
    length = ntohs(length);
    if (length < 8)
        goto fail;

    READ_WORD(flags, request);
    READ_WORD(algorithm_addr, request);
    length -= 8;

    has_description = (flags & EL_LOAD_ALGORITHM_DESCRIPTION_PRESENT) != 0;
    is_last = (flags & EL_LOAD_ALGORITHM_LAST_DATA) != 0;
    if ((flags & EL_LOAD_ALGORITHM_FLAGS_RESERVED) != 0)
        goto fail;

    if (has_description) {
        const size_t description_offset = offsetof(el_flash_algorithm_info_t, break_pointer_addr);
        const size_t description_len = sizeof(*info) - description_offset;

        if (length < description_len)
            goto fail;

        info->algorithm_addr = algorithm_addr;
        memcpy((uint8_t *)info + description_offset, request, description_len);
        request += description_len;
        length -= description_len;

        k_el_context.algorithm_loading = true;
        k_el_context.algorithm_loaded = false;
        k_el_context.pending_addr = info->ram_buffer_addr;
        k_el_context.program_received = 0;
    } else if (!k_el_context.algorithm_loading ||
               algorithm_addr != k_el_context.next_algorithm_addr) {
        goto fail;
    }

    if (length != 0 &&
        swd_write_memory(algorithm_addr, (uint8_t *)request, (uint32_t)length) == 0) {
        goto fail;
    }

    k_el_context.next_algorithm_addr = algorithm_addr + length;
    if (is_last) {
        k_el_context.algorithm_loading = false;
        k_el_context.algorithm_loaded = true;
    }

    return el_make_response(response, EL_VENDOR_STATUS_OK, EL_FLASHOS_LOAD_ALGORITHM);

fail:
    k_el_context.algorithm_loading = false;
    k_el_context.algorithm_loaded = false;
    k_el_context.next_algorithm_addr = 0;
    return el_make_response(response, EL_VENDOR_STATUS_FAILED, EL_FLASHOS_LOAD_ALGORITHM);
}

static uint32_t el_erase_sector(const uint8_t *request, uint8_t *response)
{
    const el_flash_algorithm_info_t *info = &k_el_context.flash_info;
    program_syscall_t p = { 0 };
    uint32_t address, size;
    int ret;

    if (!k_el_context.algorithm_loaded || !el_payload_length(request, 8))
        return el_make_response(response, EL_VENDOR_STATUS_FAILED, EL_FLASHOS_ERASE_SECTOR);

    // skip length
    request += 2;
    READ_WORD(address, request);
    READ_WORD(size, request);

    p.static_base = info->static_base_addr;
    p.breakpoint = info->break_pointer_addr;
    p.stack_pointer = info->stack_pointer_addr;

    if (info->blank_check_addr != 0) {
        ret = swd_flash_syscall_exec(&p,
                                     info->blank_check_addr,
                                     address,
                                     size,
                                     info->val_empty,
                                     0, FLASHALGO_RETURN_BOOL);
        if (ret)
            return el_make_response(response, EL_VENDOR_STATUS_OK, EL_FLASHOS_ERASE_SECTOR);
    }

    ret = swd_flash_syscall_exec(&p,
                                 info->erase_sector_addr,
                                 address,
                                 0,
                                 0,
                                 0, FLASHALGO_RETURN_BOOL);

    return el_make_response(response,
                            ret ? EL_VENDOR_STATUS_OK : EL_VENDOR_STATUS_FAILED,
                            EL_FLASHOS_ERASE_SECTOR);
}

uint32_t el_vendor_command(const uint8_t *request, uint8_t *response)
{
    uint8_t type;
    uint32_t ret;

    type = *request++;

    if (k_el_context.scope_failed && type != EL_VENDOR_SCOPE_EXIT)
        return el_make_response(response, EL_VENDOR_STATUS_FAILED, type);

    if (!k_el_context.is_in_scope &&
        type >= EL_FLASHOS_LOAD_ALGORITHM && type <= EL_OUTSTANDING_CONFIGURE) {
        return el_make_response(response, EL_VENDOR_STATUS_FAILED, type);
    }

    switch (type) {
    case EL_CAPABILITY:
        ret = el_capability(request, response);
        break;
    case EL_NATIVE_COMMAND_PASSTHROUGH:
        ret = el_native_command_passthrough(request, response);
        break;
    case EL_VENDOR_SCOPE_ENTER:
        if (k_el_context.is_in_scope || !el_payload_length(request, 0)) {
            ret = el_make_response(response, EL_VENDOR_STATUS_FAILED, type);
            break;
        }
        memset(&k_el_context, 0, sizeof(struct el_context));
        k_el_context.is_in_scope = true;
        k_el_context.outstanding_window = 1;
        swdhost_dap_state_reset();
        ret = el_make_response(response, EL_VENDOR_STATUS_OK, type);
        break;
    case EL_VENDOR_SCOPE_EXIT:
        if (!k_el_context.is_in_scope || !el_payload_length(request, 0)) {
            ret = el_make_response(response, EL_VENDOR_STATUS_FAILED, type);
            break;
        }
        ret = el_make_response(response, EL_VENDOR_STATUS_OK, type);
        memset(&k_el_context, 0, sizeof(struct el_context));
        k_el_context.outstanding_window = 1;
        swdhost_dap_state_reset();
        break;
    case EL_FLASHOS_LOAD_ALGORITHM:
        ret = el_load_algorithm(request, response);
        break;
    case EL_FLASHOS_EXECUTE_FUNCTION:
        ret = el_execute_function(request, response);
        break;
    case EL_FLASHOS_ERASE_SECTOR:
        ret = el_erase_sector(request, response);
        break;
    case EL_FLASHOS_PROGRAM_PAGE:
        ret = el_program_page(request, response);
        break;
    case EL_OUTSTANDING_CONFIGURE:
        ret = el_outstanding_configure(request, response);
        break;
    default:
        ret = el_make_response(response, EL_VENDOR_STATUS_FAILED, type);
        break;
    }

    if (k_el_context.is_in_scope && k_el_context.outstanding_window > 1 &&
        type != EL_VENDOR_SCOPE_EXIT && response[0] == EL_VENDOR_STATUS_FAILED) {
        k_el_context.scope_failed = true;
    }

    return ret;
}

