import tkinter
from tkinter import *
import information

class Team:
    def __init__(self, team_name):
        self.root = Tk()
        self.root.config(background="#f0f8ff")  
        self.root.wm_title(f"{team_name} - 队伍管理")
        self.root.geometry("900x500")  
        self.team_name = team_name
        
        # 创建主框架
        self.main_frame = Frame(self.root, bg="#f0f8ff")
        self.main_frame.pack(fill=BOTH, expand=True, padx=20, pady=20)
        
        # 信息展示框架
        self.info_frame = Frame(self.main_frame, bg="#f0f8ff")
        self.info_frame.pack(fill=BOTH, expand=True, pady=(0, 20))
        
        # 队员信息展示区
        self.player_name_frame = Frame(self.info_frame, bg="#f0f8ff")
        self.player_name_frame.pack(side=LEFT, fill=BOTH, expand=True, padx=5)
        
        self.player_name_label = tkinter.Label(
            self.player_name_frame, text="队员信息", 
            bg="#4682b4", fg="white", font=("Microsoft YaHei", 12, "bold"),
            padx=10, pady=5
        )
        self.player_name_label.pack(fill=X)
        
        self.player_name_text = Text(
            self.player_name_frame, height=12, width=18, 
            bg="white", fg="#333333", font=("Microsoft YaHei", 11),
            relief=SOLID, bd=1
        )
        self.player_name_text.pack(fill=BOTH, expand=True, pady=(0, 5))
        
        # 队员ID展示区
        self.player_id_frame = Frame(self.info_frame, bg="#f0f8ff")
        self.player_id_frame.pack(side=LEFT, fill=BOTH, expand=True, padx=5)
        
        self.player_id_label = tkinter.Label(
            self.player_id_frame, text="队员ID", 
            bg="#4682b4", fg="white", font=("Microsoft YaHei", 12, "bold"),
            padx=10, pady=5
        )
        self.player_id_label.pack(fill=X)
        
        self.player_id_text = Text(
            self.player_id_frame, height=12, width=12, 
            bg="white", fg="#333333", font=("Microsoft YaHei", 11),
            relief=SOLID, bd=1
        )
        self.player_id_text.pack(fill=BOTH, expand=True, pady=(0, 5))
        
        # 队员角色展示区
        self.player_role_frame = Frame(self.info_frame, bg="#f0f8ff")
        self.player_role_frame.pack(side=LEFT, fill=BOTH, expand=True, padx=5)
        
        self.player_role_label = tkinter.Label(
            self.player_role_frame, text="常用角色", 
            bg="#4682b4", fg="white", font=("Microsoft YaHei", 12, "bold"),
            padx=10, pady=5
        )
        self.player_role_label.pack(fill=X)
        
        self.player_role_text = Text(
            self.player_role_frame, height=12, width=25, 
            bg="white", fg="#333333", font=("Microsoft YaHei", 11),
            relief=SOLID, bd=1
        )
        self.player_role_text.pack(fill=BOTH, expand=True, pady=(0, 5))
        
        # 操作区域框架
        self.operation_frame = Frame(self.main_frame, bg="#f0f8ff")
        self.operation_frame.pack(fill=X, pady=10)
        
        # 输入区域
        input_frame = Frame(self.operation_frame, bg="#f0f8ff")
        input_frame.pack(fill=X, pady=10)
        
        # 队员名称输入
        self.insert_player_name_label = tkinter.Label(
            input_frame, text="队员名称:", 
            bg="#f0f8ff", fg="#333333", font=("Microsoft YaHei", 11),
            width=10, anchor=W
        )
        self.insert_player_name_label.grid(row=0, column=0, padx=(0, 5), pady=5, sticky=W)
        
        self.insert_player_name = Entry(
            input_frame, width=20, 
            bg="white", fg="#333333", font=("Microsoft YaHei", 11),
            relief=SOLID, bd=1
        )
        self.insert_player_name.grid(row=0, column=1, pady=5, sticky=EW)
        
        # 队员ID输入
        self.insert_player_id_label = tkinter.Label(
            input_frame, text="队员ID:", 
            bg="#f0f8ff", fg="#333333", font=("Microsoft YaHei", 11),
            width=10, anchor=W
        )
        self.insert_player_id_label.grid(row=1, column=0, padx=(0, 5), pady=5, sticky=W)
        
        self.insert_player_id = Entry(
            input_frame, width=20, 
            bg="white", fg="#333333", font=("Microsoft YaHei", 11),
            relief=SOLID, bd=1
        )
        self.insert_player_id.grid(row=1, column=1, pady=5, sticky=EW)
        
        # 改后ID输入
        self.insert_player_new_id_label = tkinter.Label(
            input_frame, text="改后ID:", 
            bg="#f0f8ff", fg="#333333", font=("Microsoft YaHei", 11),
            width=10, anchor=W
        )
        self.insert_player_new_id_label.grid(row=2, column=0, padx=(0, 5), pady=5, sticky=W)
        
        self.insert_player_new_id = Entry(
            input_frame, width=20, 
            bg="white", fg="#333333", font=("Microsoft YaHei", 11),
            relief=SOLID, bd=1
        )
        self.insert_player_new_id.grid(row=2, column=1, pady=5, sticky=EW)
        
        # 按钮区域
        button_frame = Frame(self.operation_frame, bg="#f0f8ff")
        button_frame.pack(fill=X, pady=10)
        
        # 按钮样式
        button_style = {
            "bg": "#5f9ea0", 
            "fg": "white", 
            "font": ("Microsoft YaHei", 11, "bold"),
            "activebackground": "#4682b4",
            "relief": FLAT,
            "bd": 0,
            "padx": 15,
            "pady": 8,
            "width": 12
        }
        
        # 操作按钮
        self.course_button = Button(
            button_frame, text="签约队员", 
            command=self.contract_player, **button_style
        )
        self.course_button.pack(side=LEFT, padx=10, pady=5)
        
        self.course_button2 = Button(
            button_frame, text="解约队员", 
            command=self.breakoff_player, **button_style
        )
        self.course_button2.pack(side=LEFT, padx=10, pady=5)
        
        self.course_button3 = Button(
            button_frame, text="队员改名", 
            command=self.rechristen_player, **button_style
        )
        self.course_button3.pack(side=LEFT, padx=10, pady=5)
        
        # 配置网格列权重
        input_frame.columnconfigure(1, weight=1)

    # 签约
    def contract_player(self):
        new_player_name = self.insert_player_name.get()
        new_player_id = self.insert_player_id.get()
        information.insert_team_player(new_player_name, new_player_id, None, None, self.team_name)
        self.update_ui()

    # 解约
    def breakoff_player(self):
        new_player_name = self.insert_player_name.get()
        information.delete_player(new_player_name)
        self.update_ui()

    # 选手改名
    def rechristen_player(self):
        old_player_id = self.insert_player_id.get()
        new_player_id = self.insert_player_new_id.get()
        information.change_player_id(new_player_id, old_player_id)
        self.update_ui()

    # 更新UI
    def update_ui(self):
        self.player_name_text.delete(1.0, END)
        self.player_id_text.delete(1.0, END)
        self.player_role_text.delete(1.0, END)
        information.display_team_player_name(self.player_name_text, self.team_name)
        information.display_team_player_id(self.player_id_text, self.team_name)
        information.display_team_player_role(self.player_role_text, self.team_name)

    def start(self):
        self.update_ui()
        self.root.mainloop()


if __name__=='__main__':
    team = Team("示例队伍")
    team.start()