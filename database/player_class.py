import tkinter
from tkinter import *
import game_class
import pymysql

def start():
    login = session_entry.get()
    password = password_entry.get()
    db = pymysql.connect(host='localhost', user='root', password='Wth14708', database='lpl', charset='utf8')
    cursor = db.cursor()
    sql = "SELECT COUNT(*) FROM users WHERE name = %s AND password = %s"
    val = (login, password)
    cursor.execute(sql, val)
    result = cursor.fetchone()[0]
    cursor.close()
    db.close()
    if result > 0:
        root.destroy()
        coa = game_class.Coagame()
        coa.start()
    else:
        # 更新错误提示标签
        error_label.config(text="用户名或密码错误，请重新输入", fg="red")

# 创建主窗口
root = Tk()
root.title("LPL赛事管理系统")
root.config(background="#f0f8ff")  

# 设置窗口大小并居中
window_width = 420
window_height = 260
screen_width = root.winfo_screenwidth()
screen_height = root.winfo_screenheight()
x_coordinate = (screen_width - window_width) // 2
y_coordinate = (screen_height - window_height) // 2
root.geometry(f"{window_width}x{window_height}+{x_coordinate}+{y_coordinate}")
root.resizable(False, False)  

# 创建主框架容器
main_frame = Frame(root, bg="#f0f8ff", padx=20, pady=20)
main_frame.pack(expand=True, fill=BOTH)

# 标题标签
title_label = Label(
    main_frame, 
    text="LPL赛事管理系统登录", 
    fg="#1e3f66", 
    bg="#f0f8ff", 
    font=("Microsoft YaHei", 16, "bold")
)
title_label.grid(row=0, column=0, columnspan=3, pady=(0, 20))

# 用户名标签和输入框
user_frame = Frame(main_frame, bg="#f0f8ff")
user_frame.grid(row=1, column=0, sticky="w", pady=5)

Label(
    user_frame, 
    text="用户名", 
    fg="#333333", 
    bg="#f0f8ff", 
    font=("Microsoft YaHei", 11)
).pack(side=LEFT, padx=(0, 10))

session_entry = Entry(
    user_frame, 
    width=22,
    font=("Microsoft YaHei", 11),
    relief=FLAT,
    highlightbackground="#a0a0a0",
    highlightthickness=1
)
session_entry.pack(side=LEFT, ipady=4)
session_entry.focus() 

# 密码标签和输入框
pass_frame = Frame(main_frame, bg="#f0f8ff")
pass_frame.grid(row=2, column=0, sticky="w", pady=10)

Label(
    pass_frame, 
    text="密码", 
    fg="#333333", 
    bg="#f0f8ff", 
    font=("Microsoft YaHei", 11)
).pack(side=LEFT, padx=(0, 10))

password_entry = Entry(
    pass_frame, 
    width=22,
    show="*",
    font=("Microsoft YaHei", 11),
    relief=FLAT,
    highlightbackground="#a0a0a0",
    highlightthickness=1
)
password_entry.pack(side=LEFT, ipady=4)

# 错误信息标签
error_label = Label(
    main_frame, 
    text="", 
    fg="red", 
    bg="#f0f8ff", 
    font=("Microsoft YaHei", 10)
)
error_label.grid(row=3, column=0, pady=(5, 10), sticky="w")

# 登录按钮
login_button = Button(
    main_frame, 
    text="登   录", 
    bg="#1e90ff", 
    fg="white", 
    font=("Microsoft YaHei", 12, "bold"),
    width=15,
    relief=FLAT,
    cursor="hand2",
    command=start
)
login_button.grid(row=4, column=0, pady=10)


copyright_label = Label(
    main_frame, 
    text="© 2023 LPL赛事管理系统", 
    fg="#666666", 
    bg="#f0f8ff", 
    font=("Microsoft YaHei", 9)
)
copyright_label.grid(row=5, column=0, pady=(15, 0))

# 启动事件循环
root.mainloop()