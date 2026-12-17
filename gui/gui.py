#!/usr/bin/env python3
"""
PlutoSDR Advanced Control GUI
with Data Saving, Response Time Measurement, and Plot Export
Supports selectable SDR ID (prefix like "1_", "2_", etc.)
"""

import tkinter as tk
from tkinter import ttk, scrolledtext, messagebox, filedialog
import serial
import serial.tools.list_ports
import threading
import queue
import time
import csv
import numpy as np
import matplotlib
matplotlib.use("TkAgg")
from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg
from matplotlib.figure import Figure

class PlutoAdvancedGUI:
    def __init__(self, root):
        self.root = root
        self.root.title("PlutoSDR Advanced Control")
        self.root.geometry("1200x800")
        self.root.protocol("WM_DELETE_WINDOW", self.on_close)

        # ---------------------------------------------------------------------
        # Serial communication
        # ---------------------------------------------------------------------
        self.serial_port = None
        self.serial_lock = threading.Lock()
        self.rx_queue = queue.Queue()
        self.running = False
        self.read_thread = None

        # ---------------------------------------------------------------------
        # SDR ID (prefix for commands)
        # ---------------------------------------------------------------------
        self.sdr_id = tk.StringVar(value="2")   # default to 2
        self.base_commands = [  # command names without prefix
            "help?",
            "register?",
            "tx_lo_freq?",
            "tx_lo_freq=",
            "tx_samp_freq?",
            "tx_samp_freq=",
            "tx_rf_bandwidth?",
            "tx_rf_bandwidth=",
            "tx1_attenuation?",
            "tx1_attenuation=",
            "tx2_attenuation?",
            "tx2_attenuation=",
            "tx_fir_en?",
            "tx_fir_en=",
            "rx_lo_freq?",
            "rx_lo_freq=",
            "rx_samp_freq?",
            "rx_samp_freq=",
            "rx_rf_bandwidth?",
            "rx_rf_bandwidth=",
            "rx1_gc_mode?",
            "rx1_gc_mode=",
            "rx2_gc_mode?",
            "rx2_gc_mode=",
            "rx1_rf_gain?",
            "rx1_rf_gain=",
            "rx2_rf_gain?",
            "rx2_rf_gain=",
            "rx_fir_en?",
            "rx_fir_en=",
            "dds_tx1_tone1_freq?",
            "dds_tx1_tone1_freq=",
            "dds_tx1_tone2_freq?",
            "dds_tx1_tone2_freq=",
            "dds_tx1_tone1_phase?",
            "dds_tx1_tone1_phase=",
            "dds_tx1_tone2_phase?",
            "dds_tx1_tone2_phase=",
            "dds_tx1_tone1_scale?",
            "dds_tx1_tone1_scale=",
            "dds_tx1_tone2_scale?",
            "dds_tx1_tone2_scale=",
            "dds_tx2_tone1_freq?",
            "dds_tx2_tone1_freq=",
            "dds_tx2_tone2_freq?",
            "dds_tx2_tone2_freq=",
            "dds_tx2_tone1_phase?",
            "dds_tx2_tone1_phase=",
            "dds_tx2_tone2_phase?",
            "dds_tx2_tone2_phase=",
            "dds_tx2_tone1_scale?",
            "dds_tx2_tone1_scale=",
            "dds_tx2_tone2_scale?",
            "dds_tx2_tone2_scale=",
            "rssi?"   # keep as "rssi?" - prefix will be added
        ]
        # The actual command list will be regenerated when SDR ID changes
        self.commands = []
        self.update_command_list()

        # ---------------------------------------------------------------------
        # Build the GUI
        # ---------------------------------------------------------------------
        self.notebook = ttk.Notebook(self.root)
        self.notebook.pack(fill=tk.BOTH, expand=True, padx=5, pady=5)

        # Tab 1: Manual Commands
        self.tab_manual = ttk.Frame(self.notebook)
        self.notebook.add(self.tab_manual, text="Manual Commands")
        self.setup_manual_tab()

        # Tab 2: Continuous RSSI
        self.tab_cont = ttk.Frame(self.notebook)
        self.notebook.add(self.tab_cont, text="Continuous RSSI")
        self.setup_continuous_tab()

        # Tab 3: Frequency Scan
        self.tab_freq_scan = ttk.Frame(self.notebook)
        self.notebook.add(self.tab_freq_scan, text="Frequency Scan")
        self.setup_freq_scan_tab()

        # Tab 4: Sampling Rate Test
        self.tab_srate = ttk.Frame(self.notebook)
        self.notebook.add(self.tab_srate, text="Sampling Rate Test")
        self.setup_srate_tab()

        # ---------------------------------------------------------------------
        # Status bar
        # ---------------------------------------------------------------------
        self.status_var = tk.StringVar()
        self.status_var.set("Disconnected")
        status_bar = ttk.Label(self.root, textvariable=self.status_var,
                               relief=tk.SUNKEN, anchor=tk.W)
        status_bar.pack(fill=tk.X, side=tk.BOTTOM, padx=5)

        # Start polling the receive queue
        self.poll_rx_queue()

    # -------------------------------------------------------------------------
    # Helper methods for SDR prefix
    # -------------------------------------------------------------------------
    def get_prefix(self):
        """Return the command prefix based on selected SDR ID."""
        return f"{self.sdr_id.get()}_"

    def update_command_list(self):
        """Regenerate the full command list with current prefix."""
        prefix = self.get_prefix()
        self.commands = [prefix + cmd for cmd in self.base_commands]
        # Update the combobox if it exists
        if hasattr(self, 'cmd_combo'):
            self.cmd_combo['values'] = self.commands

    def on_sdr_id_change(self, event=None):
        """Called when SDR ID selection changes."""
        self.update_command_list()
        # Also reset any ongoing operations to avoid prefix mismatch
        if hasattr(self, 'cont_running') and self.cont_running:
            self.cont_stop()
        if hasattr(self, 'freq_running') and self.freq_running:
            self.freq_stop()
        if hasattr(self, 'srate_running') and self.srate_running:
            self.srate_stop()
        self.log_message(f"SDR ID changed to {self.sdr_id.get()} – commands updated")

    # -------------------------------------------------------------------------
    # Serial Connection Management
    # -------------------------------------------------------------------------
    def get_serial_ports(self):
        return [port.device for port in serial.tools.list_ports.comports()]

    def refresh_ports(self):
        self.port_combo['values'] = self.get_serial_ports()

    def toggle_connection(self):
        if self.serial_port and self.serial_port.is_open:
            self.disconnect()
        else:
            self.connect()

    def connect(self):
        port = self.port_var.get().strip()
        if not port:
            messagebox.showerror("Error", "Please select a serial port")
            return
        try:
            baud_rate = int(self.baud_var.get())
            self.serial_port = serial.Serial(port, baud_rate, timeout=1)
            self.running = True
            self.read_thread = threading.Thread(target=self.serial_reader,
                                                daemon=True)
            self.read_thread.start()
            self.connect_btn.config(text="Disconnect")
            self.status_var.set(f"Connected to {port}")
            self.enable_all_controls(True)
            self.log_message(f"--- Connected to {port} ---")
        except Exception as e:
            messagebox.showerror("Connection Error", str(e))

    def disconnect(self):
        self.running = False
        if self.read_thread and self.read_thread.is_alive():
            self.read_thread.join(timeout=1)
        if self.serial_port:
            try:
                self.serial_port.close()
            except:
                pass
        self.serial_port = None
        self.connect_btn.config(text="Connect")
        self.status_var.set("Disconnected")
        self.enable_all_controls(False)
        self.log_message("--- Disconnected ---")

    def serial_reader(self):
        while self.running and self.serial_port and self.serial_port.is_open:
            try:
                line = self.serial_port.readline().decode('utf-8', errors='ignore').strip()
                if line:
                    self.rx_queue.put(line)
            except Exception as e:
                self.rx_queue.put(f"[Read error] {e}")
                break

    def poll_rx_queue(self):
        try:
            while True:
                line = self.rx_queue.get_nowait()
                self.log_message(line)
                self.route_response(line)
        except queue.Empty:
            pass
        self.root.after(100, self.poll_rx_queue)

    def route_response(self, line):
        if hasattr(self, 'cont_callback') and self.cont_callback:
            self.cont_callback(line)
        if hasattr(self, 'freq_callback') and self.freq_callback:
            self.freq_callback(line)
        if hasattr(self, 'srate_callback') and self.srate_callback:
            self.srate_callback(line)

    def send_raw_command(self, cmd):
        """Send a raw string to the serial port (thread safe)."""
        if not self.serial_port or not self.serial_port.is_open:
            messagebox.showerror("Error", "Not connected")
            return False
        try:
            # Add CRLF line ending
            full_cmd = cmd.strip() + "\r\n"
            with self.serial_lock:
                self.serial_port.write(full_cmd.encode('utf-8'))
            self.log_message(f">>> {full_cmd.strip()}")
            return True
        except Exception as e:
            messagebox.showerror("Send Error", str(e))
            return False

    def log_message(self, msg):
        self.data_text.insert(tk.END, msg + "\n")
        self.data_text.see(tk.END)

    def enable_all_controls(self, enabled):
        state = tk.NORMAL if enabled else tk.DISABLED
        self.send_btn.config(state=state)
        self.cont_start_btn.config(state=state)
        self.cont_stop_btn.config(state=tk.DISABLED)
        self.freq_start_btn.config(state=state)
        self.freq_stop_btn.config(state=tk.DISABLED)
        self.srate_start_btn.config(state=state)
        self.srate_stop_btn.config(state=tk.DISABLED)

    # -------------------------------------------------------------------------
    # Manual Commands Tab
    # -------------------------------------------------------------------------
    def setup_manual_tab(self):
        # Top frame: serial connection + SDR ID
        top_frame = ttk.LabelFrame(self.tab_manual, text="Serial Connection & SDR ID",
                                   padding=5)
        top_frame.pack(fill=tk.X, padx=5, pady=5)

        ttk.Label(top_frame, text="Port:").grid(row=0, column=0, padx=5, pady=5)
        self.port_var = tk.StringVar()
        self.port_combo = ttk.Combobox(top_frame, textvariable=self.port_var,
                                       values=self.get_serial_ports(), width=30)
        self.port_combo.grid(row=0, column=1, padx=5, pady=5)
        ttk.Button(top_frame, text="Refresh",
                   command=self.refresh_ports).grid(row=0, column=2, padx=5)
        
        ttk.Label(top_frame, text="Baud Rate:").grid(row=0, column=3, padx=5, pady=5)
        self.baud_var = tk.StringVar(value="576000")
        self.baud_combo = ttk.Combobox(top_frame, textvariable=self.baud_var,
                                       values=["9600", "19200", "38400", "57600", "115200", "230400", "460800", "576000", "921600"], width=12)
        self.baud_combo.grid(row=0, column=4, padx=5, pady=5)
        
        self.connect_btn = ttk.Button(top_frame, text="Connect",
                                      command=self.toggle_connection)
        self.connect_btn.grid(row=0, column=5, padx=5)

        # SDR ID selector
        ttk.Label(top_frame, text="SDR ID:").grid(row=0, column=6, padx=10, pady=5)
        sdr_id_combo = ttk.Combobox(top_frame, textvariable=self.sdr_id,
                                    values=["0","1","2","3","4","5" ,"6"], width=5)
        sdr_id_combo.grid(row=0, column=7, padx=5, pady=5)
        sdr_id_combo.bind('<<ComboboxSelected>>', self.on_sdr_id_change)

        # Command frame
        cmd_frame = ttk.LabelFrame(self.tab_manual, text="Command", padding=5)
        cmd_frame.pack(fill=tk.X, padx=5, pady=5)

        ttk.Label(cmd_frame, text="Select Command:").grid(row=0, column=0,
                                                          padx=5, pady=5, sticky=tk.W)
        self.cmd_var = tk.StringVar()
        self.cmd_combo = ttk.Combobox(cmd_frame, textvariable=self.cmd_var,
                                      values=self.commands, width=40)
        self.cmd_combo.grid(row=0, column=1, padx=5, pady=5, sticky=tk.W)
        self.cmd_combo.bind('<<ComboboxSelected>>', self.on_cmd_select)

        ttk.Label(cmd_frame, text="Parameter:").grid(row=1, column=0,
                                                      padx=5, pady=5, sticky=tk.W)
        self.param_var = tk.StringVar()
        self.param_entry = ttk.Entry(cmd_frame, textvariable=self.param_var,
                                     width=20, state=tk.DISABLED)
        self.param_entry.grid(row=1, column=1, padx=5, pady=5, sticky=tk.W)

        self.send_btn = ttk.Button(cmd_frame, text="Send Command",
                                   command=self.send_manual_command, state=tk.DISABLED)
        self.send_btn.grid(row=2, column=0, columnspan=2, pady=10)

        # Received data frame
        data_frame = ttk.LabelFrame(self.tab_manual, text="Received Data", padding=5)
        data_frame.pack(fill=tk.BOTH, expand=True, padx=5, pady=5)

        self.data_text = scrolledtext.ScrolledText(data_frame, wrap=tk.WORD, height=15)
        self.data_text.pack(fill=tk.BOTH, expand=True)

        ttk.Button(data_frame, text="Clear",
                   command=lambda: self.data_text.delete(1.0, tk.END)).pack(pady=5)

    def on_cmd_select(self, event=None):
        cmd = self.cmd_var.get()
        if not cmd:
            self.param_entry.config(state=tk.DISABLED)
            return
        # For 'register?' or commands ending with '=', enable parameter entry
        if cmd.endswith('=') or cmd.endswith('register?'):
            self.param_entry.config(state=tk.NORMAL)
        else:
            self.param_entry.config(state=tk.DISABLED)
            self.param_var.set("")

    def send_manual_command(self):
        cmd = self.cmd_var.get().strip()
        if not cmd:
            messagebox.showerror("Error", "No command selected")
            return

        if cmd.endswith('?'):
            if cmd.endswith('register?'):
                param = self.param_var.get().strip()
                if not param:
                    messagebox.showerror("Error", "Register address required")
                    return
                try:
                    if param.lower().startswith('0x'):
                        addr = int(param, 16)
                    else:
                        addr = int(param)
                    full_cmd = f"{cmd}{addr}"
                except ValueError:
                    messagebox.showerror("Error", "Invalid register address")
                    return
            else:
                full_cmd = cmd
        else:  # set command ending with '='
            param = self.param_var.get().strip()
            if not param:
                messagebox.showerror("Error", "Parameter required")
                return
            full_cmd = f"{cmd}{param}"

        self.send_raw_command(full_cmd)

    # -------------------------------------------------------------------------
    # Continuous RSSI Tab
    # -------------------------------------------------------------------------
    def setup_continuous_tab(self):
        main_frame = ttk.Frame(self.tab_cont)
        main_frame.pack(fill=tk.BOTH, expand=True, padx=5, pady=5)

        ctrl_frame = ttk.LabelFrame(main_frame, text="Controls", padding=5)
        ctrl_frame.pack(fill=tk.X, pady=5)

        ttk.Label(ctrl_frame, text="Interval (ms):").grid(row=0, column=0,
                                                           padx=5, pady=5)
        self.cont_interval = tk.IntVar(value=100)
        ttk.Spinbox(ctrl_frame, from_=1, to=5000, increment=10,
                    textvariable=self.cont_interval, width=10).grid(row=0, column=1,
                                                                     padx=5, pady=5)

        self.cont_start_btn = ttk.Button(ctrl_frame, text="Start",
                                         command=self.cont_start, state=tk.DISABLED)
        self.cont_start_btn.grid(row=0, column=2, padx=5, pady=5)

        self.cont_stop_btn = ttk.Button(ctrl_frame, text="Stop",
                                        command=self.cont_stop, state=tk.DISABLED)
        self.cont_stop_btn.grid(row=0, column=3, padx=5, pady=5)

        ttk.Button(ctrl_frame, text="Clear Data",
                   command=self.cont_clear).grid(row=0, column=4, padx=5, pady=5)
        ttk.Button(ctrl_frame, text="Save CSV",
                   command=self.cont_save_csv).grid(row=0, column=5, padx=5, pady=5)
        ttk.Button(ctrl_frame, text="Export Plot",
                   command=self.cont_export_plot).grid(row=0, column=6, padx=5, pady=5)

        # Statistics
        stats_frame = ttk.LabelFrame(main_frame, text="Statistics", padding=5)
        stats_frame.pack(fill=tk.X, pady=5)

        self.cont_stats = {}
        row = 0
        for stat in ["Current", "Mean", "Max", "Min", "StdDev", "Last RTT (ms)", "Avg RTT (ms)"]:
            ttk.Label(stats_frame, text=f"{stat}:").grid(row=row, column=0,
                                                          padx=5, pady=2, sticky=tk.W)
            self.cont_stats[stat] = ttk.Label(stats_frame, text="--",
                                               relief=tk.SUNKEN, width=12)
            self.cont_stats[stat].grid(row=row, column=1, padx=5, pady=2, sticky=tk.W)
            row += 1

        # Plot
        plot_frame = ttk.LabelFrame(main_frame, text="Real‑time RSSI", padding=5)
        plot_frame.pack(fill=tk.BOTH, expand=True, pady=5)

        self.cont_fig = Figure(figsize=(8, 4), dpi=100)
        self.cont_ax = self.cont_fig.add_subplot(111)
        self.cont_ax.set_xlabel("Sample")
        self.cont_ax.set_ylabel("RSSI (raw)")
        self.cont_ax.grid(True)
        self.cont_line, = self.cont_ax.plot([], [], 'b-')
        self.cont_canvas = FigureCanvasTkAgg(self.cont_fig, master=plot_frame)
        self.cont_canvas.get_tk_widget().pack(fill=tk.BOTH, expand=True)

        self.cont_data = []
        self.cont_running = False
        self.cont_callback = None
        self.cont_last_send_time = None
        self.cont_rtt_sum = 0.0
        self.cont_rtt_count = 0

    def cont_start(self):
        if not self.serial_port or not self.serial_port.is_open:
            return
        self.cont_running = True
        self.cont_start_btn.config(state=tk.DISABLED)
        self.cont_stop_btn.config(state=tk.NORMAL)
        self.cont_data.clear()
        self.cont_rtt_sum = 0.0
        self.cont_rtt_count = 0
        self.cont_callback = self.cont_handle_response
        self.cont_send_next()

    def cont_stop(self):
        self.cont_running = False
        self.cont_start_btn.config(state=tk.NORMAL)
        self.cont_stop_btn.config(state=tk.DISABLED)
        self.cont_callback = None

    def cont_clear(self):
        self.cont_data.clear()
        self.cont_rtt_sum = 0.0
        self.cont_rtt_count = 0
        self.cont_line.set_data([], [])
        self.cont_ax.relim()
        self.cont_ax.autoscale_view()
        self.cont_canvas.draw()
        for key, label in self.cont_stats.items():
            label.config(text="--")

    def cont_send_next(self):
        if self.cont_running:
            self.cont_last_send_time = time.time()
            cmd = f"{self.get_prefix()}rssi?"   # prefix + "rssi?"
            self.send_raw_command(cmd)

    def cont_handle_response(self, line):
        if not self.cont_running:
            return
        expected_prefix = f"{self.get_prefix()}rssi="
        if line.startswith(expected_prefix):
            try:
                val = int(line.split('=')[1])
                now = time.time()
                rtt_ms = (now - self.cont_last_send_time) * 1000.0 if self.cont_last_send_time else 0.0
                self.cont_data.append((now, val, rtt_ms))
                self.cont_rtt_sum += rtt_ms
                self.cont_rtt_count += 1

                samples = range(len(self.cont_data))
                rssis = [d[1] for d in self.cont_data]
                self.cont_line.set_data(samples, rssis)
                self.cont_ax.relim()
                self.cont_ax.autoscale_view()
                self.cont_canvas.draw_idle()

                if self.cont_data:
                    arr = np.array(rssis)
                    avg_rtt = self.cont_rtt_sum / self.cont_rtt_count if self.cont_rtt_count else 0
                    self.cont_stats["Current"].config(text=f"{val}")
                    self.cont_stats["Mean"].config(text=f"{arr.mean():.1f}")
                    self.cont_stats["Max"].config(text=f"{arr.max()}")
                    self.cont_stats["Min"].config(text=f"{arr.min()}")
                    self.cont_stats["StdDev"].config(text=f"{arr.std():.1f}")
                    self.cont_stats["Last RTT (ms)"].config(text=f"{rtt_ms:.2f}")
                    self.cont_stats["Avg RTT (ms)"].config(text=f"{avg_rtt:.2f}")

                self.root.after(self.cont_interval.get(), self.cont_send_next)
            except:
                pass

    def cont_save_csv(self):
        if not self.cont_data:
            messagebox.showinfo("Info", "No data to save.")
            return
        filename = filedialog.asksaveasfilename(defaultextension=".csv",
                                                filetypes=[("CSV files", "*.csv")])
        if not filename:
            return
        try:
            with open(filename, 'w', newline='') as f:
                writer = csv.writer(f)
                writer.writerow(["Timestamp", "RSSI", "RTT_ms"])
                for ts, rssi, rtt in self.cont_data:
                    writer.writerow([f"{ts:.3f}", rssi, f"{rtt:.2f}"])
            messagebox.showinfo("Success", f"Data saved to {filename}")
        except Exception as e:
            messagebox.showerror("Error", f"Failed to save: {e}")

    def cont_export_plot(self):
        if not self.cont_data:
            messagebox.showinfo("Info", "No data to export.")
            return
        filename = filedialog.asksaveasfilename(defaultextension=".png",
                                                filetypes=[("PNG files", "*.png")])
        if not filename:
            return
        try:
            self.cont_fig.savefig(filename, dpi=300)
            messagebox.showinfo("Success", f"Plot saved to {filename}")
        except Exception as e:
            messagebox.showerror("Error", f"Failed to save: {e}")

    # -------------------------------------------------------------------------
    # Frequency Scan Tab (similar changes)
    # -------------------------------------------------------------------------
    def setup_freq_scan_tab(self):
        main_frame = ttk.Frame(self.tab_freq_scan)
        main_frame.pack(fill=tk.BOTH, expand=True, padx=5, pady=5)

        ctrl_frame = ttk.LabelFrame(main_frame, text="Scan Parameters", padding=5)
        ctrl_frame.pack(fill=tk.X, pady=5)

        ttk.Label(ctrl_frame, text="Start (MHz):").grid(row=0, column=0, padx=5, pady=5, sticky=tk.W)
        self.freq_start_val = tk.DoubleVar(value=2400)
        ttk.Entry(ctrl_frame, textvariable=self.freq_start_val, width=10).grid(row=0, column=1, padx=5, pady=5)

        ttk.Label(ctrl_frame, text="Stop (MHz):").grid(row=0, column=2, padx=5, pady=5, sticky=tk.W)
        self.freq_stop_val = tk.DoubleVar(value=2500)
        ttk.Entry(ctrl_frame, textvariable=self.freq_stop_val, width=10).grid(row=0, column=3, padx=5, pady=5)

        ttk.Label(ctrl_frame, text="Step (MHz):").grid(row=1, column=0, padx=5, pady=5, sticky=tk.W)
        self.freq_step_val = tk.DoubleVar(value=10)
        ttk.Entry(ctrl_frame, textvariable=self.freq_step_val, width=10).grid(row=1, column=1, padx=5, pady=5)

        ttk.Label(ctrl_frame, text="Averages:").grid(row=1, column=2, padx=5, pady=5, sticky=tk.W)
        self.freq_avg_val = tk.IntVar(value=3)
        ttk.Spinbox(ctrl_frame, from_=1, to=10, textvariable=self.freq_avg_val, width=5).grid(row=1, column=3, padx=5, pady=5)

        self.freq_start_btn = ttk.Button(ctrl_frame, text="Start Scan", command=self.freq_start, state=tk.DISABLED)
        self.freq_start_btn.grid(row=2, column=0, padx=5, pady=10)
        self.freq_stop_btn = ttk.Button(ctrl_frame, text="Stop", command=self.freq_stop, state=tk.DISABLED)
        self.freq_stop_btn.grid(row=2, column=1, padx=5, pady=10)
        ttk.Button(ctrl_frame, text="Clear Plot", command=self.freq_clear).grid(row=2, column=2, padx=5, pady=10)
        ttk.Button(ctrl_frame, text="Save CSV", command=self.freq_save_csv).grid(row=2, column=3, padx=5, pady=10)
        ttk.Button(ctrl_frame, text="Export Plot", command=self.freq_export_plot).grid(row=2, column=4, padx=5, pady=10)

        plot_frame = ttk.LabelFrame(main_frame, text="Frequency Scan", padding=5)
        plot_frame.pack(fill=tk.BOTH, expand=True, pady=5)

        self.freq_fig = Figure(figsize=(8, 4), dpi=100)
        self.freq_ax = self.freq_fig.add_subplot(111)
        self.freq_ax.set_xlabel("Frequency (MHz)")
        self.freq_ax.set_ylabel("RSSI (raw)")
        self.freq_ax.grid(True)
        self.freq_line, = self.freq_ax.plot([], [], 'ro-')
        self.freq_canvas = FigureCanvasTkAgg(self.freq_fig, master=plot_frame)
        self.freq_canvas.get_tk_widget().pack(fill=tk.BOTH, expand=True)

        self.freq_status = ttk.Label(main_frame, text="", foreground="blue")
        self.freq_status.pack(pady=5)

        self.freq_running = False
        self.freq_callback = None
        self.freq_points = []
        self.freq_current_freq = None
        self.freq_avg_count = 0
        self.freq_avg_sum = 0
        self.freq_avg_target = 1
        self.freq_point_start_time = None

    def freq_start(self):
        try:
            start = self.freq_start_val.get()
            stop = self.freq_stop_val.get()
            step = self.freq_step_val.get()
            if start >= stop or step <= 0:
                raise ValueError
            self.freq_avg_target = self.freq_avg_val.get()
        except:
            messagebox.showerror("Error", "Invalid scan parameters")
            return

        self.freq_running = True
        self.freq_start_btn.config(state=tk.DISABLED)
        self.freq_stop_btn.config(state=tk.NORMAL)
        self.freq_points.clear()
        self.freq_line.set_data([], [])
        self.freq_ax.relim()
        self.freq_ax.autoscale_view()
        self.freq_canvas.draw_idle()

        self.freq_list = np.arange(start, stop + step/2, step).tolist()
        self.freq_index = 0
        self.freq_current_freq = None
        self.freq_avg_count = 0
        self.freq_avg_sum = 0
        self.freq_callback = self.freq_handle_response
        self.freq_status.config(text=f"Scanning: {len(self.freq_list)} points")
        self.freq_next_point()

    def freq_stop(self):
        self.freq_running = False
        self.freq_start_btn.config(state=tk.NORMAL)
        self.freq_stop_btn.config(state=tk.DISABLED)
        self.freq_callback = None
        self.freq_status.config(text="Scan stopped")

    def freq_clear(self):
        self.freq_points.clear()
        self.freq_line.set_data([], [])
        self.freq_ax.relim()
        self.freq_ax.autoscale_view()
        self.freq_canvas.draw_idle()
        self.freq_status.config(text="")

    # def freq_next_point(self):
    #     if not self.freq_running:
    #         return
    #     if self.freq_index >= len(self.freq_list):
    #         self.freq_stop()
    #         self.freq_status.config(text="Scan completed")
    #         return

    #     freq = self.freq_list[self.freq_index]
    #     self.freq_current_freq = freq
    #     self.freq_avg_count = 0
    #     self.freq_avg_sum = 0
    #     self.freq_point_start_time = time.time()
    #     cmd = f"{self.get_prefix()}rx_lo_freq={int(freq)}"
    #     self.send_raw_command(cmd)
    #     self.root.after(50, self.freq_request_rssi)

    def freq_next_point(self):
        if not self.freq_running:
            return
        if self.freq_index >= len(self.freq_list):
            self.freq_stop()
            self.freq_status.config(text="Scan completed")
            return

        freq_mhz = self.freq_list[self.freq_index]
        self.freq_current_freq = freq_mhz
        self.freq_avg_count = 0
        self.freq_avg_sum = 0
        self.freq_point_start_time = time.time()
        # Send LO frequency in MHz
        cmd = f"{self.get_prefix()}rx_lo_freq={int(freq_mhz)}"
        self.send_raw_command(cmd)
        self.freq_waiting_for_freq_ack = True
        # Wait for PLL lock, then start requesting RSSI repeatedly
        self.root.after(100, self.freq_request_rssi)

    def freq_request_rssi(self):
        if self.freq_running and self.freq_current_freq is not None:
            self.send_raw_command(f"{self.get_prefix()}rssi?")

    # def freq_handle_response(self, line):
    #     if not self.freq_running or self.freq_current_freq is None:
    #         return
    #     expected_prefix = f"{self.get_prefix()}rssi="
    #     if line.startswith(expected_prefix):
    #         try:
    #             val = int(line.split('=')[1])
    #             self.freq_avg_sum += val
    #             self.freq_avg_count += 1
    #             if self.freq_avg_count >= self.freq_avg_target:
    #                 avg = self.freq_avg_sum / self.freq_avg_count
    #                 elapsed = time.time() - self.freq_point_start_time
    #                 self.freq_points.append((self.freq_current_freq, avg, elapsed))
    #                 freqs = [p[0] for p in self.freq_points]
    #                 rssis = [p[1] for p in self.freq_points]
    #                 self.freq_line.set_data(freqs, rssis)
    #                 self.freq_ax.relim()
    #                 self.freq_ax.autoscale_view()
    #                 self.freq_canvas.draw_idle()
    #                 self.freq_index += 1
    #                 self.freq_status.config(text=f"Scanning: {self.freq_index}/{len(self.freq_list)}")
    #                 self.freq_next_point()
    #         except:
    #             pass

    def freq_handle_response(self, line):
        if not self.freq_running or self.freq_current_freq is None:
          return
        # Optional: handle acknowledgment of frequency set command
        if hasattr(self, 'freq_waiting_for_freq_ack') and self.freq_waiting_for_freq_ack:
            if line.startswith(f"{self.get_prefix()}rx_lo_freq="):
                self.freq_waiting_for_freq_ack = False
                return

        expected_prefix = f"{self.get_prefix()}rssi="
        if line.startswith(expected_prefix):
            try:
                val = int(line.split('=')[1])
                self.freq_avg_sum += val
                self.freq_avg_count += 1
                # If we still need more averages, request another RSSI
                if self.freq_avg_count < self.freq_avg_target:
                    self.root.after(50, self.freq_request_rssi)   # <-- key line
                    return
                # Enough averages collected
                avg = self.freq_avg_sum / self.freq_avg_count
                elapsed = time.time() - self.freq_point_start_time
                self.freq_points.append((self.freq_current_freq, avg, elapsed))
                # Update plot
                freqs = [p[0] for p in self.freq_points]
                rssis = [p[1] for p in self.freq_points]
                self.freq_line.set_data(freqs, rssis)
                self.freq_ax.relim()
                self.freq_ax.autoscale_view()
                self.freq_canvas.draw_idle()
                # Move to next frequency
                self.freq_index += 1
                self.freq_status.config(text=f"Scanning: {self.freq_index}/{len(self.freq_list)}")
                self.freq_next_point()
            except Exception as e:
            # Optional: print or log the error
                pass

    def freq_save_csv(self):
        if not self.freq_points:
            messagebox.showinfo("Info", "No data to save.")
            return
        filename = filedialog.asksaveasfilename(defaultextension=".csv",
                                                filetypes=[("CSV files", "*.csv")])
        if not filename:
            return
        try:
            with open(filename, 'w', newline='') as f:
                writer = csv.writer(f)
                writer.writerow(["Frequency_MHz", "RSSI", "Time_Per_Point_s"])
                for freq, rssi, t in self.freq_points:
                    writer.writerow([freq, rssi, f"{t:.3f}"])
            messagebox.showinfo("Success", f"Data saved to {filename}")
        except Exception as e:
            messagebox.showerror("Error", f"Failed to save: {e}")

    def freq_export_plot(self):
        if not self.freq_points:
            messagebox.showinfo("Info", "No data to export.")
            return
        filename = filedialog.asksaveasfilename(defaultextension=".png",
                                                filetypes=[("PNG files", "*.png")])
        if not filename:
            return
        try:
            self.freq_fig.savefig(filename, dpi=300)
            messagebox.showinfo("Success", f"Plot saved to {filename}")
        except Exception as e:
            messagebox.showerror("Error", f"Failed to save: {e}")

    # -------------------------------------------------------------------------
    # Sampling Rate Test Tab (similar changes)
    # -------------------------------------------------------------------------
    def setup_srate_tab(self):
        main_frame = ttk.Frame(self.tab_srate)
        main_frame.pack(fill=tk.BOTH, expand=True, padx=5, pady=5)

        ctrl_frame = ttk.LabelFrame(main_frame, text="Test Parameters", padding=5)
        ctrl_frame.pack(fill=tk.X, pady=5)

        ttk.Label(ctrl_frame, text="Start (Hz):").grid(row=0, column=0, padx=5, pady=5, sticky=tk.W)
        self.srate_start_val = tk.IntVar(value=2000000)
        ttk.Entry(ctrl_frame, textvariable=self.srate_start_val, width=12).grid(row=0, column=1, padx=5, pady=5)

        ttk.Label(ctrl_frame, text="Stop (Hz):").grid(row=0, column=2, padx=5, pady=5, sticky=tk.W)
        self.srate_stop_val = tk.IntVar(value=10000000)
        ttk.Entry(ctrl_frame, textvariable=self.srate_stop_val, width=12).grid(row=0, column=3, padx=5, pady=5)

        ttk.Label(ctrl_frame, text="Step (Hz):").grid(row=1, column=0, padx=5, pady=5, sticky=tk.W)
        self.srate_step_val = tk.IntVar(value=1000000)
        ttk.Entry(ctrl_frame, textvariable=self.srate_step_val, width=12).grid(row=1, column=1, padx=5, pady=5)

        ttk.Label(ctrl_frame, text="Averages:").grid(row=1, column=2, padx=5, pady=5, sticky=tk.W)
        self.srate_avg_val = tk.IntVar(value=3)
        ttk.Spinbox(ctrl_frame, from_=1, to=10, textvariable=self.srate_avg_val, width=5).grid(row=1, column=3, padx=5, pady=5)

        self.srate_start_btn = ttk.Button(ctrl_frame, text="Start Test", command=self.srate_start, state=tk.DISABLED)
        self.srate_start_btn.grid(row=2, column=0, padx=5, pady=10)
        self.srate_stop_btn = ttk.Button(ctrl_frame, text="Stop", command=self.srate_stop, state=tk.DISABLED)
        self.srate_stop_btn.grid(row=2, column=1, padx=5, pady=10)
        ttk.Button(ctrl_frame, text="Clear Plot", command=self.srate_clear).grid(row=2, column=2, padx=5, pady=10)
        ttk.Button(ctrl_frame, text="Save CSV", command=self.srate_save_csv).grid(row=2, column=3, padx=5, pady=10)
        ttk.Button(ctrl_frame, text="Export Plot", command=self.srate_export_plot).grid(row=2, column=4, padx=5, pady=10)

        plot_frame = ttk.LabelFrame(main_frame, text="Sampling Rate vs RSSI", padding=5)
        plot_frame.pack(fill=tk.BOTH, expand=True, pady=5)

        self.srate_fig = Figure(figsize=(8, 4), dpi=100)
        self.srate_ax = self.srate_fig.add_subplot(111)
        self.srate_ax.set_xlabel("Sampling Rate (MHz)")
        self.srate_ax.set_ylabel("RSSI (raw)")
        self.srate_ax.grid(True)
        self.srate_line, = self.srate_ax.plot([], [], 'go-')
        self.srate_canvas = FigureCanvasTkAgg(self.srate_fig, master=plot_frame)
        self.srate_canvas.get_tk_widget().pack(fill=tk.BOTH, expand=True)

        self.srate_status = ttk.Label(main_frame, text="", foreground="blue")
        self.srate_status.pack(pady=5)

        self.srate_running = False
        self.srate_callback = None
        self.srate_points = []
        self.srate_current_rate = None
        self.srate_avg_count = 0
        self.srate_avg_sum = 0
        self.srate_avg_target = 1
        self.srate_point_start_time = None

    def srate_start(self):
        try:
            start = self.srate_start_val.get()
            stop = self.srate_stop_val.get()
            step = self.srate_step_val.get()
            if start >= stop or step <= 0:
                raise ValueError
            self.srate_avg_target = self.srate_avg_val.get()
        except:
            messagebox.showerror("Error", "Invalid test parameters")
            return

        self.srate_running = True
        self.srate_start_btn.config(state=tk.DISABLED)
        self.srate_stop_btn.config(state=tk.NORMAL)
        self.srate_points.clear()
        self.srate_line.set_data([], [])
        self.srate_ax.relim()
        self.srate_ax.autoscale_view()
        self.srate_canvas.draw_idle()

        self.srate_list = np.arange(start, stop + step/2, step).tolist()
        self.srate_index = 0
        self.srate_current_rate = None
        self.srate_avg_count = 0
        self.srate_avg_sum = 0
        self.srate_callback = self.srate_handle_response
        self.srate_status.config(text=f"Testing: {len(self.srate_list)} points")
        self.srate_next_point()

    def srate_stop(self):
        self.srate_running = False
        self.srate_start_btn.config(state=tk.NORMAL)
        self.srate_stop_btn.config(state=tk.DISABLED)
        self.srate_callback = None
        self.srate_status.config(text="Test stopped")

    def srate_clear(self):
        self.srate_points.clear()
        self.srate_line.set_data([], [])
        self.srate_ax.relim()
        self.srate_ax.autoscale_view()
        self.srate_canvas.draw_idle()
        self.srate_status.config(text="")

    def srate_next_point(self):
        if not self.srate_running:
            return
        if self.srate_index >= len(self.srate_list):
            self.srate_stop()
            self.srate_status.config(text="Test completed")
            return

        rate = self.srate_list[self.srate_index]
        self.srate_current_rate = rate
        self.srate_avg_count = 0
        self.srate_avg_sum = 0
        self.srate_point_start_time = time.time()
        cmd = f"{self.get_prefix()}rx_samp_freq={int(rate)}"
        self.send_raw_command(cmd)
        self.root.after(100, self.srate_request_rssi)

    def srate_request_rssi(self):
        if self.srate_running and self.srate_current_rate is not None:
            self.send_raw_command(f"{self.get_prefix()}rssi?")

    def srate_handle_response(self, line):
        if not self.srate_running or self.srate_current_rate is None:
            return
        expected_prefix = f"{self.get_prefix()}rssi="
        if line.startswith(expected_prefix):
            try:
                val = int(line.split('=')[1])
                self.srate_avg_sum += val
                self.srate_avg_count += 1
                if self.srate_avg_count >= self.srate_avg_target:
                    avg = self.srate_avg_sum / self.srate_avg_count
                    elapsed = time.time() - self.srate_point_start_time
                    rate_mhz = self.srate_current_rate / 1e6
                    self.srate_points.append((rate_mhz, avg, elapsed))
                    rates = [p[0] for p in self.srate_points]
                    rssis = [p[1] for p in self.srate_points]
                    self.srate_line.set_data(rates, rssis)
                    self.srate_ax.relim()
                    self.srate_ax.autoscale_view()
                    self.srate_canvas.draw_idle()
                    self.srate_index += 1
                    self.srate_status.config(text=f"Testing: {self.srate_index}/{len(self.srate_list)}")
                    self.srate_next_point()
            except:
                pass

    def srate_save_csv(self):
        if not self.srate_points:
            messagebox.showinfo("Info", "No data to save.")
            return
        filename = filedialog.asksaveasfilename(defaultextension=".csv",
                                                filetypes=[("CSV files", "*.csv")])
        if not filename:
            return
        try:
            with open(filename, 'w', newline='') as f:
                writer = csv.writer(f)
                writer.writerow(["SamplingRate_MHz", "RSSI", "Time_Per_Point_s"])
                for rate, rssi, t in self.srate_points:
                    writer.writerow([rate, rssi, f"{t:.3f}"])
            messagebox.showinfo("Success", f"Data saved to {filename}")
        except Exception as e:
            messagebox.showerror("Error", f"Failed to save: {e}")

    def srate_export_plot(self):
        if not self.srate_points:
            messagebox.showinfo("Info", "No data to export.")
            return
        filename = filedialog.asksaveasfilename(defaultextension=".png",
                                                filetypes=[("PNG files", "*.png")])
        if not filename:
            return
        try:
            self.srate_fig.savefig(filename, dpi=300)
            messagebox.showinfo("Success", f"Plot saved to {filename}")
        except Exception as e:
            messagebox.showerror("Error", f"Failed to save: {e}")

    # -------------------------------------------------------------------------
    # Cleanup
    # -------------------------------------------------------------------------
    def on_close(self):
        self.disconnect()
        self.root.destroy()


if __name__ == "__main__":
    root = tk.Tk()
    app = PlutoAdvancedGUI(root)
    root.mainloop()