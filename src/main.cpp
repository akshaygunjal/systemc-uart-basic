#include <systemc>
#include "uart_tx.h"
#include "uart_rx.h"

using namespace sc_core;

int sc_main(int argc, char* argv[]) {

    sc_clock clk("clk", 10, SC_NS);
    sc_signal<bool> uart_wire;

    uart_tx tx("uart_tx");
    tx.clk(clk);
    tx.tx(uart_wire);

    uart_rx rx("uart_rx");
    rx.clk(clk);
    rx.rx(uart_wire);

    // 🔹 VCD
    sc_trace_file* tf = sc_create_vcd_trace_file("uart_tx_rx_wave");
    sc_trace(tf, clk,        "clk");
    sc_trace(tf, uart_wire,  "uart_wire");
    sc_trace(tf, rx.data_valid, "rx_data_valid");
    sc_trace(tf, rx.rx_data,    "rx_data");

    // Let system settle
    sc_start(50, SC_NS);

    uint8_t sent = 0x55;
    std::cout << "TX sending: 0x" << std::hex << (int)sent << std::endl;
    tx.send(sent);

    sc_start(2000, SC_NS);

    if (rx.data_valid) {
        std::cout << "RX received: 0x"
                  << std::hex << (int)rx.rx_data << std::endl;
    }

    sc_close_vcd_trace_file(tf);
    return 0;
}
