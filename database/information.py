import pymysql
import numpy as np
from tkinter import *

# 添加队员
def insert_team_player(player_name, player_id, common_role1, common_role2, team_name):
    db = pymysql.connect(host='localhost', user='root', password='Wth14708', database='lpl', charset='utf8')
    cursor = db.cursor()
    sql = "INSERT INTO player (player_name, player_id, common_role1, common_role2, team_name) " \
          "VALUES (%s, %s, %s, %s, %s)"
    val = (player_name, player_id, common_role1, common_role2, team_name)

    try:
        cursor.execute(sql, val)
        db.commit()
    except :
        db.rollback()  # 回滚到上一次提交的状态
        print("队伍不存在或该昵称已被占用，该队员添加申请不通过。")

    # 关闭游标和数据库连接
    cursor.close()
    db.close()

# 添加队伍
def insert_team(team_name, coach, team_leader):
    db = pymysql.connect(host='localhost', user='root', password='Wth14708', database='lpl', charset='utf8')
    cursor = db.cursor()
    sql = "insert into team (team_name, coach, team_leader) values (%s, %s, %s)"
    val = (team_name, coach, team_leader)

    try:
        cursor.execute(sql, val)
        db.commit()
    except :
        db.rollback()  # 回滚到上一次提交的状态
        print("队伍添加失败。")

    # 关闭游标和数据库连接
    cursor.close()
    db.close()

# 添加新一届
def insert_coa_game_session(session, champion_team, player_mvp):
    db = pymysql.connect(host='localhost', user='root', password='Wth14708', database='lpl', charset='utf8')
    cursor = db.cursor()
    sql = "insert into abyss_game (session, champion_team, player_mvp) values (%s, %s, %s)"
    val = (session, champion_team, player_mvp)

    try:
        cursor.execute(sql, val)
        db.commit()
    except :
        db.rollback()  # 回滚到上一次提交的状态
        print("新一轮赛事添加失败！！！")

    # 关闭游标和数据库连接
    cursor.close()
    db.close()

# 删除队员
def delete_player(player_name):
    db = pymysql.connect(host='localhost', user='root', password='Wth14708', database='lpl', charset='utf8')
    cursor = db.cursor()
    sql = "delete from player where player_name = %s "
    val = (player_name,)
    try:
        cursor.execute(sql, val)
        db.commit()
    except :
        db.rollback()  # 回滚到上一次提交的状态
        print("该队员曾获得FMVP，无法删除队员！！！")

    # 关闭游标和数据库连接
    cursor.close()
    db.close()

# 删除队伍
def delete_team(team_name):
    db = pymysql.connect(host='localhost', user='root', password='Wth14708', database='lpl', charset='utf8')
    cursor = db.cursor()
    sql = "delete from team where team_name = %s "
    val = (team_name,)
    try:
        cursor.execute('START TRANSACTION')
        cursor.execute(sql, val)
        db.commit()
    except Exception as e:
        db.rollback()  # 若出现错误，则回滚到上一次提交的状态
        print("该队伍曾获得某赛事冠军，无法删除该队伍！！！")

    # 关闭游标和数据库连接
    cursor.close()
    db.close()

# 打印选手信息
def display_player(text, player_name):
    db = pymysql.connect(host='localhost', user='root', password='Wth14708', database='lpl', charset='utf8')
    cursor = db.cursor()
    sql = "select * from player where player_name = %s "
    val = (player_name,)
    cursor.execute(sql, val)
    col = []
    for i in list(np.array(cursor.description)):
        col.append(i[0])
    text.insert(END, '%s %4s %4s %4s %4s' % tuple(col[0:5]))
    text.insert(END, '\n')
    result = cursor.fetchall()

    for row in result:
        text.insert(END, '%s %4s %4s %4s %4s' % tuple(row[0:5]))
        text.insert(END, '\n')

    # 关闭游标和数据库连接
    cursor.close()
    db.close()

# 显示某支队伍信息
def display_team(text, team_name):
    db = pymysql.connect(host='localhost', user='root', password='Wth14708', database='lpl', charset='utf8')
    cursor = db.cursor()
    sql = "select * from team  where team_name = %s "
    val = (team_name,)
    cursor.execute(sql, val)
    col = []
    for i in list(np.array(cursor.description)):
        col.append(i[0])
    text.insert(END, '%s %4s %4s' % tuple(col[0:3]))
    text.insert(END, '\n')
    result = cursor.fetchall()

    for row in result:
        text.insert(END, '%s %4s %4s' % tuple(row[0:3]))
        text.insert(END, '\n')

    cursor.close()
    db.close()

# 显示全部队伍的信息
def display_team_all(text):
    db = pymysql.connect(host='localhost', user='root', password='Wth14708', database='lpl', charset='utf8')
    cursor = db.cursor()
    sql = "select * from team"
    cursor.execute(sql)
    col = []
    for i in list(np.array(cursor.description)):
        col.append(i[0])
    text.insert(END, '%s %4s %4s' % tuple(col[0:3]))
    text.insert(END, '\n')
    result = cursor.fetchall()

    for row in result:
        text.insert(END, '%s %4s %4s' % tuple(row[0:3]))
        text.insert(END, '\n')

    cursor.close()
    db.close()

# 显示获得某届赛事的冠军队伍及其FMVP选手
def display_coa_champion_fmvp(text, session):
    db = pymysql.connect(host='localhost', user='root', password='Wth14708', database='lpl', charset='utf8')
    cursor = db.cursor()
    sql = "select champion_team,player_mvp from abyss_game where session = %s "
    val = (session,)
    cursor.execute(sql, val)
    col = []
    for i in list(np.array(cursor.description)):
        col.append(i[0])
    text.insert(END, '%s %4s' % tuple(col[0:2]))
    text.insert(END, '\n')
    result = cursor.fetchall()

    for row in result:
        text.insert(END, '%s %4s' % tuple(row[0:2]))
        text.insert(END, '\n')

    cursor.close()
    db.close()

# 显示所有的赛事中获得冠军的队伍及其FMVP选手
def display_coa_champion_fmvp_all(text):
    db = pymysql.connect(host='localhost', user='root', password='Wth14708', database='lpl', charset='utf8')
    cursor = db.cursor()
    sql = "select session,champion_team,player_mvp from abyss_game"
    cursor.execute(sql)
    col = []
    for i in list(np.array(cursor.description)):
        col.append(i[0])
    text.insert(END, '%s %4s %4s' % tuple(col[0:3]))
    text.insert(END, '\n')
    result = cursor.fetchall()

    for row in result:
        text.insert(END, '%s %4s %4s' % tuple(row[0:3]))
        text.insert(END, '\n')

    cursor.close()
    db.close()

# 显示队伍的队员
def display_team_player_name(text, team_name):
    db = pymysql.connect(host='localhost', user='root', password='Wth14708', database='lpl', charset='utf8')
    cursor = db.cursor()
    sql = "select player_name from player where team_name = '%s' " % team_name
    cursor.execute(sql)
    col = []
    for i in list(np.array(cursor.description)):
        col.append(i[0])
    text.insert(END, col)
    text.insert(END, '\n')
    result = cursor.fetchall()

    for row in result:
        text.insert(END, row)
        text.insert(END, '\n')

    cursor.close()
    db.close()

# 显示队伍的队员id
def display_team_player_id(text, team_name):
    db = pymysql.connect(host='localhost', user='root', password='Wth14708', database='lpl', charset='utf8')
    cursor = db.cursor()
    sql = "select player_id from player where team_name = '%s' " % team_name
    cursor.execute(sql)
    col = []
    for i in list(np.array(cursor.description)):
        col.append(i[0])
    text.insert(END, col)
    text.insert(END, '\n')
    result = cursor.fetchall()

    for row in result:
        text.insert(END, row)
        text.insert(END, '\n')

    cursor.close()
    db.close()

# 显示队伍选手的常用角色
def display_team_player_role(text, team_name):
    db = pymysql.connect(host='localhost', user='root', password='Wth14708', database='lpl', charset='utf8')
    cursor = db.cursor()
    sql = "select common_role1,common_role2 from player  where team_name = '%s' " % team_name
    cursor.execute(sql)
    col = []
    for i in list(np.array(cursor.description)):
        col.append(i[0])
    text.insert(END, '%s %4s' % tuple(col[0:2]))
    text.insert(END, '\n')
    result = cursor.fetchall()

    for row in result:
        text.insert(END, '%s %4s' % tuple(row[0:2]))
        text.insert(END, '\n')

    cursor.close()
    db.close()

# 队伍改名
def change_team_name(newteam_name, oldteam_name):
    db = pymysql.connect(
        host='localhost', 
        user='root', 
        password='Wth14708', 
        database='lpl', 
        charset='utf8'
    )
    cursor = db.cursor()
    
    # 1. 添加调试输出
    print(f"尝试将队伍 {oldteam_name} 改名为 {newteam_name}")
    
    # 2. 使用参数化查询防止SQL注入
    sql = "CALL updateteam_name(%s, %s)"
    val = (newteam_name, oldteam_name)
    
    try:
        # 3. 执行SQL并获取结果
        cursor.execute(sql, val)
        
        # 4. 检查受影响的行数
        if cursor.rowcount > 0:
            print(f"成功将 {oldteam_name} 改名为 {newteam_name}")
            db.commit()
        else:
            print(f"未找到队伍 {oldteam_name}，改名失败")
            db.rollback()
            
    except pymysql.Error as e:
        # 5. 捕获具体数据库错误
        db.rollback()
        print(f"数据库错误: {e.args[0]} - {e.args[1]}")
        print(f"错误代码: {e.args[0]}")
        
    except Exception as e:
        # 6. 捕获其他异常
        db.rollback()
        print(f"发生错误: {str(e)}")
        
    finally:
        # 7. 确保关闭连接
        cursor.close()
        db.close()

# 选手改名
def change_player_id(newplayer_id, oldplayer_id):
    db = pymysql.connect(
        host='localhost', 
        user='root', 
        password='Wth14708', 
        database='lpl', 
        charset='utf8'
    )
    cursor = db.cursor()
    
    try:
        print(f"尝试将选手ID {oldplayer_id} 改为 {newplayer_id}")
        
        # 开始事务
        db.begin()
        
        # 1. 检查旧ID是否存在
        cursor.execute("SELECT COUNT(*) FROM player WHERE player_id = %s", (oldplayer_id,))
        if cursor.fetchone()[0] == 0:
            print(f"错误：数据库中不存在ID为 {oldplayer_id} 的选手")
            db.rollback()
            return
            
        # 2. 检查新ID是否已存在
        cursor.execute("SELECT COUNT(*) FROM player WHERE player_id = %s", (newplayer_id,))
        if cursor.fetchone()[0] > 0:
            print(f"错误：新ID {newplayer_id} 已存在")
            db.rollback()
            return
            
        # 3. 执行更新
        cursor.execute("UPDATE player SET player_id = %s WHERE player_id = %s", 
                      (newplayer_id, oldplayer_id))
        
        # 4. 更新相关表（如果有外键引用）
        # cursor.execute("UPDATE match SET player_id = %s WHERE player_id = %s", 
        #               (newplayer_id, oldplayer_id))
        
        db.commit()
        print(f"成功将选手ID {oldplayer_id} 改为 {newplayer_id}")
            
    except pymysql.Error as e:
        db.rollback()
        print(f"数据库错误: {e.args[0]} - {e.args[1]}")
        print(f"错误代码: {e.args[0]}")
        
    except Exception as e:
        db.rollback()
        print(f"未知错误: {str(e)}")
        
    finally:
        cursor.close()
        db.close()

# 修改密码
def change_game_password(new_password, old_password, session):
    db = pymysql.connect(host='localhost', user='root', password='Wth14708', database='lpl', charset='utf8')
    cursor = db.cursor()
    sql = "UPDATE abyss_game SET password1 = %s WHERE password1 = %s AND session = %s"
    # 执行 SQL 语句
    try:
        cursor.execute(sql, (new_password, old_password, session))
        # 提交更改
        db.commit()
        print("修改密码成功~")
    except Exception as e:
        # 回滚到上一次提交的状态
        db.rollback()
        print("修改密码失败~")

    # 关闭数据库连接
    cursor.close()
    db.close()


def select_select_rescue_assist_player(text, team_name):
    db = pymysql.connect(host='localhost', user='root', password='Wth14708', database='lpl', charset='utf8')
    cursor = db.cursor()
    sql = "select * from player_common_role_definition where team_name = %s"
    val = team_name
    cursor.execute(sql, val)
    col = []
    for i in list(np.array(cursor.description)):
        col.append(i[0])
    text.insert(END, '%s %4s %4s %4s' % tuple(col[0:4]))
    text.insert(END, '\n')
    result = cursor.fetchall()

    for row in result:
        text.insert(END, '%s %4s %4s %4s' % tuple(row[0:4]))
        text.insert(END, '\n')

    cursor.close()
    db.close()
