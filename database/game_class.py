import tkinter
from tkinter import *
import team_class
import information

class Coagame:
    def __init__(self):
        self.root = Tk()
        self.root.config(background="#f0f8ff")  # 更柔和的背景色
        self.root.wm_title("LPL赛事管理系统")
        self.root.geometry("1000x700")  # 稍微增大窗口尺寸
        
        # 创建主框架
        self.main_frame = Frame(self.root, bg="#f0f8ff")
        self.main_frame.pack(fill=BOTH, expand=True, padx=20, pady=20)
        
        # 左侧面板 - 队伍信息
        self.left_frame = Frame(self.main_frame, bg="#f0f8ff")
        self.left_frame.pack(side=LEFT, fill=BOTH, expand=True, padx=10, pady=10)
        
        # 中间面板 - 赛事信息
        self.center_frame = Frame(self.main_frame, bg="#f0f8ff")
        self.center_frame.pack(side=LEFT, fill=BOTH, expand=True, padx=10, pady=10)
        
        # 右侧面板 - 操作区
        self.right_frame = Frame(self.main_frame, bg="#f0f8ff")
        self.right_frame.pack(side=LEFT, fill=Y, padx=10, pady=10)
        
        # 参赛队伍信息
        self.coa_team_label = tkinter.Label(
            self.left_frame, text="参赛队伍信息", 
            bg="#4682b4", fg="white", font=("Microsoft YaHei", 14, "bold"),
            padx=10, pady=5, width=20
        )
        self.coa_team_label.pack(fill=X, pady=(0, 5))
        
        self.coa_team_text = Text(
            self.left_frame, height=15, width=30, 
            bg="white", fg="#333333", font=("Microsoft YaHei", 11),
            relief=SOLID, bd=1
        )
        self.coa_team_text.pack(fill=BOTH, expand=True)
        
        # 特殊选手信息
        self.special_player_label = tkinter.Label(
            self.left_frame, text="选手特别数据", 
            bg="#4682b4", fg="white", font=("Microsoft YaHei", 14, "bold"),
            padx=10, pady=5, width=20
        )
        self.special_player_label.pack(fill=X, pady=(10, 5))
        
        self.special_player_taxt = Text(
            self.left_frame, height=10, width=30, 
            bg="white", fg="#333333", font=("Microsoft YaHei", 11),
            relief=SOLID, bd=1
        )
        self.special_player_taxt.pack(fill=BOTH, expand=True)
        
        # 往届赛事结果
        self.champion_fmvp_label = tkinter.Label(
            self.center_frame, text="往届赛事结果", 
            bg="#4682b4", fg="white", font=("Microsoft YaHei", 14, "bold"),
            padx=10, pady=5, width=25
        )
        self.champion_fmvp_label.pack(fill=X, pady=(0, 5))
        
        self.champion_fmvp_text = Text(
            self.center_frame, height=25, width=35, 
            bg="white", fg="#333333", font=("Microsoft YaHei", 11),
            relief=SOLID, bd=1
        )
        self.champion_fmvp_text.pack(fill=BOTH, expand=True)
        
        # 操作区域
        self.operation_label = tkinter.Label(
            self.right_frame, text="队伍管理", 
            bg="#4682b4", fg="white", font=("Microsoft YaHei", 14, "bold"),
            padx=10, pady=5, width=15
        )
        self.operation_label.pack(fill=X, pady=(0, 10))
        
        # 输入框框架
        input_frame = Frame(self.right_frame, bg="#f0f8ff")
        input_frame.pack(fill=X, pady=5)
        
        # 队伍名称输入
        self.insert_old_team_name_label = tkinter.Label(
            input_frame, text="队伍名称:", 
            bg="#f0f8ff", fg="#333333", font=("Microsoft YaHei", 11),
            width=8, anchor=W
        )
        self.insert_old_team_name_label.grid(row=0, column=0, padx=(0, 5), pady=5, sticky=W)
        
        self.insert_old_team_name = Entry(
            input_frame, width=15, 
            bg="white", fg="#333333", font=("Microsoft YaHei", 11),
            relief=SOLID, bd=1
        )
        self.insert_old_team_name.grid(row=0, column=1, pady=5, sticky=EW)
        
        # 改后名称输入
        self.insert_new_team_name_label = tkinter.Label(
            input_frame, text="改后名称:", 
            bg="#f0f8ff", fg="#333333", font=("Microsoft YaHei", 11),
            width=8, anchor=W
        )
        self.insert_new_team_name_label.grid(row=1, column=0, padx=(0, 5), pady=5, sticky=W)
        
        self.insert_new_team_name = Entry(
            input_frame, width=15, 
            bg="white", fg="#333333", font=("Microsoft YaHei", 11),
            relief=SOLID, bd=1
        )
        self.insert_new_team_name.grid(row=1, column=1, pady=5, sticky=EW)
        
        # 赛事输入
        self.insert_coa_session_label = tkinter.Label(
            input_frame, text="赛事:", 
            bg="#f0f8ff", fg="#333333", font=("Microsoft YaHei", 11),
            width=8, anchor=W
        )
        self.insert_coa_session_label.grid(row=2, column=0, padx=(0, 5), pady=5, sticky=W)
        
        self.insert_coa_session = Entry(
            input_frame, width=15, 
            bg="white", fg="#333333", font=("Microsoft YaHei", 11),
            relief=SOLID, bd=1
        )
        self.insert_coa_session.grid(row=2, column=1, pady=5, sticky=EW)
        
        # MVP选手输入
        self.insert_player_name_label = tkinter.Label(
            input_frame, text="MVP选手:", 
            bg="#f0f8ff", fg="#333333", font=("Microsoft YaHei", 11),
            width=8, anchor=W
        )
        self.insert_player_name_label.grid(row=3, column=0, padx=(0, 5), pady=5, sticky=W)
        
        self.insert_player_name = Entry(
            input_frame, width=15, 
            bg="white", fg="#333333", font=("Microsoft YaHei", 11),
            relief=SOLID, bd=1
        )
        self.insert_player_name.grid(row=3, column=1, pady=5, sticky=EW)
        
        # 按钮框架
        button_frame = Frame(self.right_frame, bg="#f0f8ff")
        button_frame.pack(fill=X, pady=15)
        
        # 按钮样式
        button_style = {
            "bg": "#5f9ea0", 
            "fg": "white", 
            "font": ("Microsoft YaHei", 11, "bold"),
            "activebackground": "#4682b4",
            "relief": FLAT,
            "bd": 0,
            "padx": 10,
            "pady": 8,
            "width": 12
        }
        
        # 操作按钮
        self.course_button = Button(
            button_frame, text="添加队伍", 
            command=self.insert_team, **button_style
        )
        self.course_button.grid(row=0, column=0, pady=8, sticky=EW)
        
        self.course_button2 = Button(
            button_frame, text="解散队伍", 
            command=self.delete_team, **button_style
        )
        self.course_button2.grid(row=1, column=0, pady=8, sticky=EW)
        
        self.course_button3 = Button(
            button_frame, text="队伍改名", 
            command=self.rechristen_team, **button_style
        )
        self.course_button3.grid(row=2, column=0, pady=8, sticky=EW)
        
        self.course_button4 = Button(
            button_frame, text="队伍详情", 
            command=self.jump_team, **button_style
        )
        self.course_button4.grid(row=3, column=0, pady=8, sticky=EW)
        
        self.course_button5 = Button(
            button_frame, text="添加赛事", 
            command=self.change_session, **button_style
        )
        self.course_button5.grid(row=4, column=0, pady=8, sticky=EW)
        
        self.course_button7 = Button(
            button_frame, text="刷新数据", 
            command=self.update_ui, **button_style
        )
        self.course_button7.grid(row=5, column=0, pady=8, sticky=EW)
        
        # 配置网格列权重
        input_frame.columnconfigure(1, weight=1)
        button_frame.columnconfigure(0, weight=1)

    #   添加队伍
    def insert_team(self):
        new_team_name = self.insert_old_team_name.get()
        information.insert_team(new_team_name, None, None)
        self.update_ui()

    #   解散队伍
    def delete_team(self):
        team_name = self.insert_old_team_name.get()
        information.delete_team(team_name)
        self.update_ui()

    #   队伍改名
    def rechristen_team(self):
        old_team_name = self.insert_old_team_name.get()
        new_team_name = self.insert_new_team_name.get()
        information.change_team_name(new_team_name, old_team_name)
        self.update_ui()

    #   跳转队伍信息界面
    def jump_team(self):
        team_name = self.insert_old_team_name.get()
        teamjump = team_class.Team(team_name)
        teamjump.start()

    
    def change_session(self):
        session = self.insert_coa_session.get()
        player_mvp = self.insert_player_name.get()
        champion_team = self.insert_old_team_name.get()
       
        information.insert_coa_game_session(session, champion_team, player_mvp)
        self.update_ui()

    def update_ui(self):
        team_name = self.insert_old_team_name.get()
        self.coa_team_text.delete(1.0, END)
        self.champion_fmvp_text.delete(1.0, END)
        self.special_player_taxt.delete(1.0, END)
        information.display_team_all(self.coa_team_text)
        information.display_coa_champion_fmvp_all(self.champion_fmvp_text)
        information.select_select_rescue_assist_player(self.special_player_taxt, team_name)

    def start(self):
        self.update_ui()
        self.root.mainloop()


if __name__=='__main__':
    coa = Coagame()
    coa.start()