#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
串口数据采集软件 
显示列：时间 | 编号 | 是否迟到
"""

import sys
import os
import tkinter as tk
from tkinter import ttk, filedialog, messagebox, scrolledtext
import serial
import csv
import json
import time
import threading
from datetime import datetime
import serial.tools.list_ports
from collections import deque
import traceback

class CustomSerialDataCollector:
    def __init__(self):
        self.root = tk.Tk()
        self.root.title("考勤数据采集")
        self.root.geometry("1100x850")
        
        # 配置参数（已按单片机格式调整）
        self.config = {
            "serial_port": "COM4",            # 根据实际修改
            "baudrate": 115200,               # 与单片机一致
            "file_path": "data.csv",
            "data_start": "$",                # 开始符
            "data_end": "#",                  # 结束符
            "data_separator": ",",            # 分隔符
            "data_columns": ["编号", "打卡情况"],  # 两个数据列
            "show_data": True,
            "max_records": 0,
            "save_interval": 100,
            "max_display_rows": 1000
        }
        
        # 串口对象
        self.serial_port = None
        self.is_collecting = False
        self.record_count = 0
        self.stop_event = threading.Event()
        self.data_buffer = ""  # 数据缓冲区
        
        # 数据队列，用于管理显示的数据
        self.data_queue = deque(maxlen=self.config["max_display_rows"])
        
        # 提前定义所有tkinter变量
        self.port_var = None
        self.baud_var = None
        self.start_marker_var = None
        self.end_marker_var = None
        self.separator_var = None
        self.columns_var = None
        self.file_var = None
        self.count_var = None
        self.last_data_var = None
        self.speed_var = None
        self.columns_count_var = None
        self.status_var = None
        
        # UI组件
        self.tree = None
        self.tree_container = None
        self.v_scrollbar = None
        self.h_scrollbar = None
        
        # 创建UI
        self.create_ui()
        
        # 居中显示
        self.center_window()
        
        # 加载配置
        self.load_config()
        
        # 显示数据格式说明
        self.show_format_info()
    
    def center_window(self):
        """窗口居中显示"""
        self.root.update_idletasks()
        width = self.root.winfo_width()
        height = self.root.winfo_height()
        x = (self.root.winfo_screenwidth() // 2) - (width // 2)
        y = (self.root.winfo_screenheight() // 2) - (height // 2)
        self.root.geometry(f'{width}x{height}+{x}+{y}')
    
    def show_format_info(self):
        """显示数据格式说明"""
        self.update_status("=" * 60)
        self.update_status("串口数据采集软件  - 考勤数据采集")
        self.update_status("=" * 60)
        self.update_status("数据格式说明:")
        self.update_status(f"开始符: {self.config['data_start']}")
        self.update_status(f"结束符: {self.config['data_end']}")
        self.update_status(f"分隔符: {self.config['data_separator']}")
        self.update_status(f"数据列: {', '.join(self.config['data_columns'])}")
        
        # 根据数据列数量生成示例
        example_values = ["1", "1"]  # 示例值
        columns_count = len(self.config['data_columns'])
        if columns_count > 0:
            example_data = self.config['data_separator'].join(example_values[:columns_count])
            example_str = f"{self.config['data_start']}{example_data}{self.config['data_end']}"
            self.update_status(f"示例: {example_str}")
        
        self.update_status("=" * 60)
    
    def create_ui(self):
        """创建用户界面"""
        # 主框架
        main_frame = ttk.Frame(self.root, padding="10")
        main_frame.pack(fill=tk.BOTH, expand=True)
        
        # 标题
        title_label = ttk.Label(
            main_frame, 
            text="串口数据采集软件 V3.0 - 考勤数据采集", 
            font=("Arial", 16, "bold"),
            foreground="#0066CC"
        )
        title_label.pack(pady=(0, 10))
        
        # 配置区域
        config_frame = ttk.LabelFrame(main_frame, text="串口与数据配置", padding="10")
        config_frame.pack(fill=tk.X, pady=(0, 10))
        
        # 串口配置
        serial_frame = ttk.Frame(config_frame)
        serial_frame.pack(fill=tk.X, pady=5)
        
        ttk.Label(serial_frame, text="串口号:").pack(side=tk.LEFT, padx=(0, 5))
        self.port_var = tk.StringVar(value=self.config["serial_port"])
        self.port_combo = ttk.Combobox(
            serial_frame,
            textvariable=self.port_var,
            width=12,
            state="readonly"
        )
        self.port_combo.pack(side=tk.LEFT, padx=5)
        
        ttk.Label(serial_frame, text="波特率:").pack(side=tk.LEFT, padx=(20, 5))
        self.baud_var = tk.StringVar(value=str(self.config["baudrate"]))
        self.baud_combo = ttk.Combobox(
            serial_frame,
            textvariable=self.baud_var,
            values=['9600', '19200', '38400', '57600', '115200', '230400', '460800', '921600'],
            width=10,
            state="readonly"
        )
        self.baud_combo.pack(side=tk.LEFT, padx=5)
        
        ttk.Button(serial_frame, text="刷新端口", command=self.refresh_ports, width=10).pack(side=tk.LEFT, padx=(20, 0))
        
        # 数据格式配置
        format_frame = ttk.LabelFrame(config_frame, text="数据格式配置", padding="10")
        format_frame.pack(fill=tk.X, pady=10)
        
        # 第一行：开始符和结束符
        marker_frame = ttk.Frame(format_frame)
        marker_frame.pack(fill=tk.X, pady=5)
        
        ttk.Label(marker_frame, text="开始符:").pack(side=tk.LEFT, padx=(0, 5))
        self.start_marker_var = tk.StringVar(value=self.config["data_start"])
        start_entry = ttk.Entry(marker_frame, textvariable=self.start_marker_var, width=5)
        start_entry.pack(side=tk.LEFT, padx=5)
        
        ttk.Label(marker_frame, text="结束符:").pack(side=tk.LEFT, padx=(20, 5))
        self.end_marker_var = tk.StringVar(value=self.config["data_end"])
        end_entry = ttk.Entry(marker_frame, textvariable=self.end_marker_var, width=5)
        end_entry.pack(side=tk.LEFT, padx=5)
        
        ttk.Label(marker_frame, text="分隔符:").pack(side=tk.LEFT, padx=(20, 5))
        self.separator_var = tk.StringVar(value=self.config["data_separator"])
        separator_entry = ttk.Entry(marker_frame, textvariable=self.separator_var, width=5)
        separator_entry.pack(side=tk.LEFT, padx=5)
        
        # 第二行：数据列配置
        columns_frame = ttk.Frame(format_frame)
        columns_frame.pack(fill=tk.X, pady=5)
        
        ttk.Label(columns_frame, text="数据列名称:").pack(side=tk.LEFT, padx=(0, 5))
        self.columns_var = tk.StringVar(value=", ".join(self.config["data_columns"]))
        self.columns_entry = ttk.Entry(columns_frame, textvariable=self.columns_var, width=50)
        self.columns_entry.pack(side=tk.LEFT, fill=tk.X, expand=True, padx=(0, 5))
        
        ttk.Button(columns_frame, text="应用", command=self.update_columns, width=8).pack(side=tk.LEFT)
        
        # 第三行：格式说明
        format_info_frame = ttk.Frame(format_frame)
        format_info_frame.pack(fill=tk.X, pady=5)
        
        columns_count = len(self.config["data_columns"])
        example_values = ["1", "1"][:columns_count]
        example_data = self.config["data_separator"].join(example_values)
        example_text = f"格式示例: {self.config['data_start']}{example_data}{self.config['data_end']} ({columns_count}列)"
        
        self.example_label = ttk.Label(
            format_info_frame, 
            text=example_text,
            font=("Arial", 9),
            foreground="#0066CC"
        )
        self.example_label.pack(side=tk.LEFT)
        
        # 文件配置
        file_frame = ttk.Frame(config_frame)
        file_frame.pack(fill=tk.X, pady=5)
        
        ttk.Label(file_frame, text="保存文件:").pack(side=tk.LEFT, padx=(0, 5))
        self.file_var = tk.StringVar(value=self.config["file_path"])
        self.file_entry = ttk.Entry(file_frame, textvariable=self.file_var, width=40)
        self.file_entry.pack(side=tk.LEFT, fill=tk.X, expand=True, padx=(0, 5))
        
        ttk.Button(file_frame, text="浏览", command=self.browse_file, width=8).pack(side=tk.LEFT)
        
        # 控制按钮
        control_frame = ttk.Frame(config_frame)
        control_frame.pack(fill=tk.X, pady=10)
        
        button_width = 12
        
        self.start_btn = ttk.Button(control_frame, text="开始采集", command=self.start_collection, width=button_width)
        self.start_btn.pack(side=tk.LEFT, padx=5)
        
        self.stop_btn = ttk.Button(control_frame, text="停止采集", command=self.stop_collection, width=button_width, state=tk.DISABLED)
        self.stop_btn.pack(side=tk.LEFT, padx=5)
        
        ttk.Button(control_frame, text="测试串口", command=self.test_serial, width=button_width).pack(side=tk.LEFT, padx=5)
        
        ttk.Button(control_frame, text="保存配置", command=self.save_config, width=button_width).pack(side=tk.LEFT, padx=5)
        
        ttk.Button(control_frame, text="清空表格", command=self.clear_table, width=button_width).pack(side=tk.LEFT, padx=5)
        
        ttk.Button(control_frame, text="导出数据", command=self.export_data, width=button_width).pack(side=tk.LEFT, padx=5)
        
        # 数据显示区域
        data_frame = ttk.LabelFrame(main_frame, text="数据记录表", padding="10")
        data_frame.pack(fill=tk.BOTH, expand=True, pady=(10, 0))
        
        # 创建Treeview框架
        self.tree_container = ttk.Frame(data_frame)
        self.tree_container.pack(fill=tk.BOTH, expand=True)
        
        # 创建数据表格（列顺序已调整）
        self.create_data_table()
        
        # 状态显示区域
        status_frame = ttk.LabelFrame(main_frame, text="状态信息", padding="10")
        status_frame.pack(fill=tk.X, pady=(10, 0))
        
        # 状态文本区域
        self.status_text = scrolledtext.ScrolledText(
            status_frame, 
            height=5, 
            wrap=tk.WORD, 
            font=("Consolas", 9),
            bg="#F5F5F5"
        )
        self.status_text.pack(fill=tk.BOTH, expand=True)
        
        # 状态栏
        status_bar_frame = ttk.Frame(main_frame)
        status_bar_frame.pack(fill=tk.X, pady=(10, 0))
        
        # 记录计数
        self.count_var = tk.StringVar(value="已记录: 0 条")
        count_label = ttk.Label(status_bar_frame, textvariable=self.count_var, font=("Arial", 10, "bold"))
        count_label.pack(side=tk.LEFT, padx=(0, 20))
        
        # 最后一条数据
        self.last_data_var = tk.StringVar(value="最后数据: 无")
        last_data_label = ttk.Label(status_bar_frame, textvariable=self.last_data_var, font=("Arial", 10))
        last_data_label.pack(side=tk.LEFT, padx=(0, 20))
        
        # 采集速度
        self.speed_var = tk.StringVar(value="速度: 0 条/秒")
        speed_label = ttk.Label(status_bar_frame, textvariable=self.speed_var, font=("Arial", 10))
        speed_label.pack(side=tk.LEFT, padx=(0, 20))
        
        # 数据列数
        self.columns_count_var = tk.StringVar(value=f"数据列: {len(self.config['data_columns'])}")
        columns_count_label = ttk.Label(status_bar_frame, textvariable=self.columns_count_var, font=("Arial", 10))
        columns_count_label.pack(side=tk.LEFT)
        
        # 底部状态栏
        self.status_var = tk.StringVar(value="就绪")
        status_bar = ttk.Label(main_frame, textvariable=self.status_var, relief=tk.SUNKEN, anchor=tk.W)
        status_bar.pack(side=tk.BOTTOM, fill=tk.X, pady=(10, 0))
        
        # 绑定键盘事件
        self.root.bind('<Escape>', lambda e: self.stop_collection())
        self.root.bind('<Control-s>', lambda e: self.save_config())
        self.root.bind('<Control-c>', lambda e: self.clear_table())
        self.root.bind('<Control-e>', lambda e: self.export_data())
        self.root.bind('<Control-a>', lambda e: self.update_columns())
    
    def create_data_table(self):
        """创建数据表格，调整列顺序：时间、编号、是否迟到，并隐藏序号列"""
        # 如果Treeview已存在，先销毁旧的
        if self.tree:
            self.tree.destroy()
        if hasattr(self, 'v_scrollbar') and self.v_scrollbar:
            self.v_scrollbar.destroy()
        if hasattr(self, 'h_scrollbar') and self.h_scrollbar:
            self.h_scrollbar.destroy()
        
        # 固定列：序号（隐藏）、时间
        fixed_columns = ["序号", "时间"]
        # 动态列：用户定义的数据列（编号、是否迟到）
        dynamic_columns = self.config["data_columns"]
        
        # 所有列（用于内部存储）
        all_columns = fixed_columns + dynamic_columns
        
        # 显示列的顺序：时间、编号、是否迟到（序号隐藏）
        display_columns = ["时间"] + dynamic_columns
        
        # 创建Treeview，使用显示列顺序
        self.tree = ttk.Treeview(self.tree_container, columns=all_columns, show="headings", height=15)
        
        # 设置列标题和宽度
        column_widths = {
            "序号": 0,          # 宽度为0，隐藏
            "时间": 150,
        }
        for col in dynamic_columns:
            column_widths[col] = 100
        
        # 设置所有列的显示属性和标题
        for col in all_columns:
            self.tree.heading(col, text=col)
            width = column_widths.get(col, 100)
            self.tree.column(col, width=width, anchor="center")
        
        # 调整显示顺序：先显示“时间”，再显示动态列
        # 注意：Treeview的列顺序由 columns 参数决定，我们已将其设为 all_columns，
        # 但为了界面显示顺序，我们重新排列 heading 的顺序（不改变内部存储顺序）：
        # 实际上 Treeview 的列显示顺序就是 columns 参数给定的顺序，所以我们需要重新定义 columns 顺序
        # 更简单：在创建时 columns 直接设置为 display_columns 顺序，但这样会丢失序号列。
        # 我们保留序号列但让其不可见（宽度0），并重新定义 columns 顺序为 [时间, 编号, 是否迟到, 序号]？但这样插入数据时顺序会乱。
        # 最佳方案：让 columns 按显示顺序排列，并隐藏序号列（宽度0），但插入数据时需按此顺序构造 values。
        # 为简化，我们让 columns = ["时间"] + dynamic_columns，同时保留序号列作为内部属性（不显示）。
        # 但这样导出时需要额外处理。保持原样，只修改显示顺序。
        # 因为原代码中插入数据时使用的顺序是 [序号,时间,值1,值2]，现在我们将表格列顺序改为 [时间,序号,值1,值2] 即可。
        # 用户看到的第一列是时间，第二列是序号（但序号宽度为0不可见），第三列编号，第四列是否迟到。
        # 但这样“是否迟到”变成了第四列，不符合要求。所以我们重新定义列顺序为 [时间,编号,是否迟到,序号] 并将序号宽度0。
        # 这样插入数据时需要重新排列 values 顺序。
        # 我们在这里重新定义 columns 顺序为显示顺序，并在插入时调整。
        
        # 重新定义 columns 顺序：时间、编号、是否迟到、序号（序号隐藏）
        new_all_columns = ["时间"] + dynamic_columns + ["序号"]
        self.tree["columns"] = new_all_columns
        # 设置标题
        self.tree.heading("时间", text="时间")
        for i, col in enumerate(dynamic_columns):
            self.tree.heading(col, text=col)
        self.tree.heading("序号", text="序号")
        # 设置宽度
        self.tree.column("时间", width=150, anchor="center")
        for col in dynamic_columns:
            self.tree.column(col, width=100, anchor="center")
        self.tree.column("序号", width=0, anchor="center")  # 隐藏
        
        # 添加滚动条
        self.v_scrollbar = ttk.Scrollbar(self.tree_container, orient=tk.VERTICAL, command=self.tree.yview)
        self.tree.configure(yscrollcommand=self.v_scrollbar.set)
        self.h_scrollbar = ttk.Scrollbar(self.tree_container, orient=tk.HORIZONTAL, command=self.tree.xview)
        self.tree.configure(xscrollcommand=self.h_scrollbar.set)
        
        # 布局
        self.tree.grid(row=0, column=0, sticky="nsew")
        self.v_scrollbar.grid(row=0, column=1, sticky="ns")
        self.h_scrollbar.grid(row=1, column=0, sticky="ew")
        self.tree_container.grid_rowconfigure(0, weight=1)
        self.tree_container.grid_columnconfigure(0, weight=1)
    
    def update_columns(self):
        """更新数据列"""
        if self.is_collecting:
            messagebox.showwarning("警告", "正在采集数据中，请先停止采集！")
            return
            
        try:
            # 解析用户输入的数据列名称
            columns_text = self.columns_var.get().strip()
            if not columns_text:
                messagebox.showwarning("警告", "请输入数据列名称！")
                return
            
            # 分割列名称
            new_columns = [col.strip() for col in columns_text.split(",") if col.strip()]
            
            if not new_columns:
                messagebox.showwarning("警告", "请输入至少一个数据列名称！")
                return
            
            # 更新配置
            old_columns = self.config["data_columns"]
            self.config["data_columns"] = new_columns
            
            # 清空数据队列
            self.data_queue.clear()
            
            # 重新创建表格
            self.create_data_table()
            
            # 更新数据列数显示
            self.columns_count_var.set(f"数据列: {len(new_columns)}")
            
            # 更新示例显示
            columns_count = len(new_columns)
            example_values = ["1", "1"][:columns_count]
            example_data = self.config["data_separator"].join(example_values)
            example_text = f"格式示例: {self.config['data_start']}{example_data}{self.config['data_end']} ({columns_count}列)"
            self.example_label.config(text=example_text)
            
            # 更新状态
            self.update_status(f"数据列已更新: {', '.join(old_columns)} -> {', '.join(new_columns)}")
            
        except Exception as e:
            messagebox.showerror("错误", f"更新数据列失败:\n{str(e)}")
    
    def refresh_ports(self):
        """刷新串口列表"""
        try:
            ports = serial.tools.list_ports.comports()
            port_list = []
            for port in ports:
                port_list.append(port.device)
            
            if port_list:
                self.port_combo['values'] = port_list
                self.update_status(f"发现 {len(port_list)} 个串口设备")
            else:
                self.port_combo['values'] = [f"COM{i}" for i in range(1, 21)]
                self.update_status("未发现串口设备，使用默认列表")
        except Exception as e:
            self.update_status(f"刷新端口失败: {e}")
    
    def browse_file(self):
        """选择保存文件"""
        filename = filedialog.asksaveasfilename(
            defaultextension=".csv",
            filetypes=[("CSV文件", "*.csv"), ("所有文件", "*.*")],
            initialfile="data.csv"
        )
        if filename:
            self.file_var.set(filename)
            self.update_status(f"保存文件: {os.path.basename(filename)}")
    
    def export_data(self):
        """导出数据到新文件（保留原格式：序号、时间、编号、是否迟到）"""
        if not self.data_queue:
            messagebox.showwarning("警告", "没有数据可以导出！")
            return
        
        filename = filedialog.asksaveasfilename(
            defaultextension=".csv",
            filetypes=[("CSV文件", "*.csv"), ("Excel文件", "*.xlsx"), ("文本文件", "*.txt")],
            initialfile=f"export_{datetime.now().strftime('%Y%m%d_%H%M%S')}.csv"
        )
        
        if filename:
            try:
                with open(filename, 'w', newline='', encoding='utf-8') as f:
                    csv_writer = csv.writer(f)
                    
                    # 写入表头（序号、时间、编号、是否迟到）
                    header = ["序号", "时间"] + self.config["data_columns"]
                    csv_writer.writerow(header)
                    
                    # 写入数据（data_queue中存储的是[序号,时间,值1,值2,...]）
                    for record in self.data_queue:
                        csv_writer.writerow(record)
                    
                self.update_status(f"数据已导出到: {filename}")
                messagebox.showinfo("成功", f"数据已成功导出到:\n{filename}")
            except Exception as e:
                self.update_status(f"导出数据失败: {e}")
                messagebox.showerror("错误", f"导出数据失败:\n{str(e)}")
    
    def save_config(self):
        """保存配置"""
        try:
            # 获取当前配置
            self.config.update({
                "serial_port": self.port_var.get(),
                "baudrate": int(self.baud_var.get()),
                "file_path": self.file_var.get(),
                "data_start": self.start_marker_var.get(),
                "data_end": self.end_marker_var.get(),
                "data_separator": self.separator_var.get(),
                "data_columns": [col.strip() for col in self.columns_var.get().split(",") if col.strip()]
            })
            
            # 保存配置
            with open("config.json", "w", encoding="utf-8") as f:
                json.dump(self.config, f, indent=2, ensure_ascii=False)
            
            self.update_status("配置已保存")
            return True
        except Exception as e:
            messagebox.showerror("错误", f"保存配置失败:\n{str(e)}")
            self.update_status("保存配置失败")
            return False
    
    def load_config(self):
        """加载配置"""
        try:
            if os.path.exists("config.json"):
                with open("config.json", "r", encoding="utf-8") as f:
                    loaded_config = json.load(f)
                    self.config.update(loaded_config)
                    
                    # 更新UI
                    self.port_var.set(self.config["serial_port"])
                    self.baud_var.set(str(self.config["baudrate"]))
                    self.file_var.set(self.config["file_path"])
                    self.start_marker_var.set(self.config.get("data_start", "$"))
                    self.end_marker_var.set(self.config.get("data_end", "#"))
                    self.separator_var.set(self.config.get("data_separator", ","))
                    
                    # 更新数据列显示
                    columns = self.config.get("data_columns", ["编号", "是否迟到"])
                    self.columns_var.set(", ".join(columns))
                
                self.refresh_ports()
                self.update_status("配置已加载")
        except Exception as e:
            print(f"加载配置失败: {e}")
    
    def update_status(self, message):
        """更新状态信息"""
        timestamp = datetime.now().strftime("%H:%M:%S")
        self.status_text.insert(tk.END, f"[{timestamp}] {message}\n")
        self.status_text.see(tk.END)
        self.status_var.set(message)
    
    def test_serial(self):
        """测试串口连接"""
        port = self.port_var.get()
        baudrate = int(self.baud_var.get())
        
        self.update_status(f"正在测试串口 {port}...")
        
        try:
            # 尝试打开串口
            ser = serial.Serial(
                port=port,
                baudrate=baudrate,
                timeout=2,
                bytesize=serial.EIGHTBITS,
                parity=serial.PARITY_NONE,
                stopbits=serial.STOPBITS_ONE
            )
            
            if ser.is_open:
                self.update_status(f"✓ 串口 {port} 连接成功")
                
                # 尝试读取数据
                ser.reset_input_buffer()
                start_time = time.time()
                data_received = False
                
                # 读取数据
                while time.time() - start_time < 5:
                    if ser.in_waiting > 0:
                        data = ser.read(ser.in_waiting)
                        try:
                            text = data.decode('utf-8', 'ignore')
                            
                            if text:
                                self.update_status(f"收到原始数据: {repr(text)}")
                                
                                # 尝试解析数据
                                start_marker = self.start_marker_var.get()
                                end_marker = self.end_marker_var.get()
                                separator = self.separator_var.get()
                                
                                # 查找数据包
                                packets = self.extract_data_packets(text, start_marker, end_marker)
                                
                                if packets:
                                    for packet in packets:
                                        self.update_status(f"找到数据包: {repr(packet)}")
                                        
                                        # 解析数据包
                                        values = self.parse_data_packet(packet, start_marker, end_marker, separator)
                                        
                                        if values:
                                            # 显示解析结果
                                            columns = self.config["data_columns"]
                                            result_str = ""
                                            for i, val in enumerate(values):
                                                if i < len(columns):
                                                    result_str += f"{columns[i]}: {val}  "
                                                else:
                                                    result_str += f"值{i+1}: {val}  "
                                            
                                            self.update_status(f"解析结果: {result_str}")
                                    
                                    messagebox.showinfo("测试成功", 
                                        f"串口连接成功！\n\n"
                                        f"收到数据并成功解析。\n"
                                        f"请确认数据格式是否正确。")
                                else:
                                    messagebox.showwarning("测试完成", 
                                        f"串口连接成功！\n\n"
                                        f"收到数据: {repr(text)}\n"
                                        f"但未找到完整的数据包（开始符{start_marker}和结束符{end_marker}）。\n"
                                        f"请检查数据格式。")
                                
                                data_received = True
                                break
                        except:
                            hex_data = data.hex()
                            self.update_status(f"收到原始数据(十六进制): {hex_data}")
                            messagebox.showinfo("测试成功", 
                                f"串口连接成功！\n\n收到原始数据(十六进制):\n{hex_data}")
                            data_received = True
                            break
                
                if not data_received:
                    messagebox.showwarning("测试完成", 
                        "串口连接成功，但未收到数据。\n请检查设备是否正在发送数据。")
                
                ser.close()
            else:
                self.update_status(f"✗ 串口 {port} 打开失败")
                messagebox.showerror("错误", "串口打开失败")
                
        except serial.SerialException as e:
            self.update_status(f"✗ 串口连接失败")
            messagebox.showerror("错误", 
                f"串口连接失败:\n{str(e)}\n\n请检查：\n1. 串口设备是否连接\n2. 串口号是否正确\n3. 是否有其他程序占用")
        except Exception as e:
            self.update_status("测试出错")
            messagebox.showerror("错误", f"测试过程中出错:\n{str(e)}")
    
    def extract_data_packets(self, data, start_marker, end_marker):
        """从数据中提取完整的数据包"""
        packets = []
        start_idx = 0
        
        while True:
            # 查找开始符
            start_pos = data.find(start_marker, start_idx)
            if start_pos == -1:
                break
            
            # 查找结束符
            end_pos = data.find(end_marker, start_pos)
            if end_pos == -1:
                break
            
            # 提取数据包
            packet = data[start_pos:end_pos + len(end_marker)]
            packets.append(packet)
            
            # 更新搜索位置
            start_idx = end_pos + len(end_marker)
        
        return packets
    
    def parse_data_packet(self, packet, start_marker, end_marker, separator):
        """解析数据包"""
        if not packet.startswith(start_marker) or not packet.endswith(end_marker):
            return None
        
        # 提取数据内容
        content = packet[len(start_marker):-len(end_marker)]
        
        # 分割数据
        parts = content.split(separator)
        
        # 尝试转换为浮点数（考勤数据为整数，但保留通用性）
        values = []
        for part in parts:
            try:
                value = float(part.strip())
                # 如果值是整数，转换为整数显示
                if value.is_integer():
                    value = int(value)
                values.append(value)
            except ValueError:
                # 如果不能转换为浮点数，保持原样
                values.append(part.strip())
        
        return values
    
    def clear_table(self):
        """清空表格数据"""
        if self.is_collecting:
            messagebox.showwarning("警告", "采集正在进行中，无法清空表格！")
            return
        
        if messagebox.askyesno("确认", "确定要清空表格中的所有数据吗？"):
            if self.tree:
                for item in self.tree.get_children():
                    self.tree.delete(item)
            
            self.record_count = 0
            self.count_var.set("已记录: 0 条")
            self.last_data_var.set("最后数据: 无")
            self.data_queue.clear()
            self.update_status("表格已清空")
    
    def start_collection(self):
        """开始采集"""
        if self.is_collecting:
            return
        
        port = self.port_var.get()
        baudrate = int(self.baud_var.get())
        file_path = self.file_var.get()
        start_marker = self.start_marker_var.get()
        end_marker = self.end_marker_var.get()
        separator = self.separator_var.get()
        
        # 验证输入
        if not port:
            messagebox.showerror("错误", "请选择串口号")
            return
        
        if not file_path:
            messagebox.showerror("错误", "请选择保存文件")
            return
        
        # 获取数据列
        columns = self.config["data_columns"]
        if not columns:
            messagebox.showerror("错误", "请设置至少一个数据列！")
            return
        
        # 清空数据缓冲区
        self.data_buffer = ""
        
        # 更新UI状态
        self.is_collecting = True
        self.start_btn.config(state=tk.DISABLED)
        self.stop_btn.config(state=tk.NORMAL)
        self.record_count = 0
        self.count_var.set("已记录: 0 条")
        self.speed_var.set("速度: 0 条/秒")
        
        # 清空状态窗口
        self.status_text.delete(1.0, tk.END)
        
        self.update_status("=" * 60)
        self.update_status("开始数据采集")
        self.update_status("=" * 60)
        self.update_status(f"串口: {port}, 波特率: {baudrate}")
        self.update_status(f"保存到: {os.path.basename(file_path)}")
        self.update_status(f"数据列: {', '.join(columns)}")
        self.update_status(f"数据格式: {start_marker}值1{separator}值2{separator}...{end_marker}")
        self.update_status("按ESC键停止采集")
        self.update_status("=" * 60)
        
        # 打开串口
        try:
            self.serial_port = serial.Serial(
                port=port,
                baudrate=baudrate,
                timeout=1,
                bytesize=serial.EIGHTBITS,
                parity=serial.PARITY_NONE,
                stopbits=serial.STOPBITS_ONE
            )
            
            # 清空缓冲区
            self.serial_port.reset_input_buffer()
            self.serial_port.reset_output_buffer()
            
            # 启动数据采集线程
            self.stop_event.clear()
            self.collect_thread = threading.Thread(
                target=self.collect_data, 
                args=(file_path, start_marker, end_marker, separator, columns),
                daemon=True
            )
            self.collect_thread.start()
            
        except Exception as e:
            self.update_status(f"打开串口失败: {str(e)}")
            messagebox.showerror("错误", f"打开串口失败:\n{str(e)}")
            self.is_collecting = False
            self.start_btn.config(state=tk.NORMAL)
            self.stop_btn.config(state=tk.DISABLED)
    
    def collect_data(self, file_path, start_marker, end_marker, separator, expected_columns):
        """采集数据线程"""
        start_time = time.time()
        last_update_time = start_time
        records_since_last_update = 0
        
        # 准备文件
        try:
            with open(file_path, 'w', newline='', encoding='utf-8') as f:
                csv_writer = csv.writer(f)
                
                # 写入表头：序号、时间、数据列
                header = ["序号", "时间"] + expected_columns
                csv_writer.writerow(header)
                
                while self.is_collecting and not self.stop_event.is_set():
                    try:
                        # 读取数据
                        if self.serial_port.in_waiting > 0:
                            data = self.serial_port.read(self.serial_port.in_waiting)
                            
                            if data:
                                try:
                                    # 解码数据并添加到缓冲区
                                    new_text = data.decode('utf-8', 'ignore')
                                    self.data_buffer += new_text
                                    
                                    # 提取并处理所有完整的数据包
                                    packets = self.extract_data_packets(self.data_buffer, start_marker, end_marker)
                                    
                                    for packet in packets:
                                        # 解析数据包
                                        values = self.parse_data_packet(packet, start_marker, end_marker, separator)
                                        
                                        if values:
                                            # 记录时间
                                            timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
                                            self.record_count += 1
                                            records_since_last_update += 1
                                            
                                            # 构建行数据
                                            row_data = [self.record_count, timestamp] + values
                                            
                                            # 写入CSV
                                            csv_writer.writerow(row_data)
                                            
                                            # 添加到数据队列
                                            self.data_queue.append(row_data)
                                            
                                            # 更新UI（需要在主线程中执行）
                                            self.root.after(0, self.update_data_display, row_data)
                                            
                                            # 更新最后一条数据
                                            data_str = ", ".join([f"{val}" for val in values])
                                            self.root.after(0, self.last_data_var.set, 
                                                f"最后数据: {data_str}")
                                            
                                            # 更新速度
                                            current_time = time.time()
                                            if current_time - last_update_time >= 1.0:
                                                speed = records_since_last_update / (current_time - last_update_time)
                                                self.root.after(0, self.speed_var.set, 
                                                    f"速度: {speed:.1f} 条/秒")
                                                last_update_time = current_time
                                                records_since_last_update = 0
                                            
                                            # 定期更新计数
                                            if self.record_count % 10 == 0:
                                                self.root.after(0, self.count_var.set, 
                                                    f"已记录: {self.record_count} 条")
                                                
                                            # 定期更新状态
                                            if self.record_count % 50 == 0:
                                                self.root.after(0, self.update_status, 
                                                    f"已记录 {self.record_count} 条数据")
                                        
                                        # 从缓冲区中移除已处理的数据包
                                        packet_end = self.data_buffer.find(packet) + len(packet)
                                        self.data_buffer = self.data_buffer[packet_end:]
                                        
                                except Exception as e:
                                    # 解码错误
                                    print(f"处理数据出错: {e}")
                                    self.data_buffer = ""  # 清空缓冲区
                        else:
                            # 没有数据，短暂休眠
                            time.sleep(0.01)
                    
                    except Exception as e:
                        print(f"读取数据出错: {e}")
                        time.sleep(0.1)
        
        except Exception as e:
            self.root.after(0, self.update_status, f"文件写入错误: {str(e)}")
        
        finally:
            # 关闭串口
            if self.serial_port:
                try:
                    self.serial_port.close()
                except:
                    pass
            
            # 更新UI状态
            self.root.after(0, self.collection_finished)
    
    def update_data_display(self, row_data):
        """更新数据显示，调整顺序以匹配表格列顺序"""
        # row_data = [序号, 时间, 值1, 值2, ...]
        # 表格列顺序：时间、值1、值2、序号（序号隐藏）
        # 构造新的 values 列表用于插入
        display_values = [row_data[1]] + row_data[2:] + [row_data[0]]
        
        # 插入到表格
        self.tree.insert("", tk.END, values=display_values)
        
        # 如果超过最大显示行数，删除最早的行
        if len(self.tree.get_children()) > self.config["max_display_rows"]:
            first_item = self.tree.get_children()[0]
            self.tree.delete(first_item)
        
        # 滚动到最后
        children = self.tree.get_children()
        if children:
            self.tree.see(children[-1])
        
        # 更新计数
        self.count_var.set(f"已记录: {self.record_count} 条")
    
    def stop_collection(self):
        """停止采集"""
        if self.is_collecting:
            self.is_collecting = False
            self.stop_event.set()
            self.update_status("正在停止采集...")
    
    def collection_finished(self):
        """采集完成后的清理"""
        self.is_collecting = False
        self.start_btn.config(state=tk.NORMAL)
        self.stop_btn.config(state=tk.DISABLED)
        
        self.update_status("=" * 60)
        self.update_status(f"采集完成，共记录 {self.record_count} 条数据")
        self.update_status("=" * 60)
        
        # 显示统计信息
        messagebox.showinfo("采集完成", 
            f"数据采集已完成！\n\n"
            f"总记录数: {self.record_count} 条\n"
            f"数据列数: {len(self.config['data_columns'])} 列\n"
            f"保存文件: {self.file_var.get()}\n"
            f"\n数据已保存为CSV格式，可用Excel打开查看。")
    
    def run(self):
        """运行程序"""
        # 绑定窗口关闭事件
        def on_closing():
            if self.is_collecting:
                if messagebox.askyesno("确认", "采集正在进行中，确定要退出吗？"):
                    self.stop_collection()
                    time.sleep(0.5)  # 等待一下
                    self.save_config()
                    self.root.destroy()
            else:
                self.save_config()
                self.root.destroy()
        
        self.root.protocol("WM_DELETE_WINDOW", on_closing)
        
        # 运行主循环
        self.root.mainloop()

def main():
    """主函数"""
    print("=" * 60)
    print("  考勤数据采集")
    print("=" * 60)
    
    # 检查必要的库
    try:
        import serial
    except ImportError:
        print("错误：缺少pyserial库！")
        print("请安装：pip install pyserial")
        input("按回车键退出...")
        return
    
    try:
        app = CustomSerialDataCollector()
        app.run()
    except Exception as e:
        print(f"程序运行出错: {e}")
        traceback.print_exc()
        input("按回车键退出...")

if __name__ == "__main__":
    main()