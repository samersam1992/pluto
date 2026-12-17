`timescale 1ns/100ps

module led(
    input  clk,
    output reg led
);

// Counter to control the blinking frequency
reg [31:0] counter = 0;

always @(posedge clk) begin
    // Increment the counter
    counter <= counter + 1;
    
    // Toggle the LED based on the counter value
    if (counter == 500000) begin // Adjust this value to change the blinking speed
        counter <= 0;
        led <= ~led; // Toggle the LED
    end
end

endmodule


