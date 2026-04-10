
SET SQL_MODE="NO_AUTO_VALUE_ON_ZERO";
SET FOREIGN_KEY_CHECKS=0;  -- 暂时关闭外键约束检查

/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8 */;

DELIMITER //

-- 更新玩家名称的存储过程
CREATE DEFINER=`root`@`localhost` PROCEDURE `updateplayer_name`(
    IN new_player_name VARCHAR(255),
    IN old_player_name VARCHAR(255)
)
BEGIN
   UPDATE player 
   SET player_name = new_player_name 
   WHERE player_name = old_player_name;
END //

-- 更新队伍名称的存储过程
CREATE DEFINER=`root`@`localhost` PROCEDURE `updateteam_name`(
    IN new_team_name VARCHAR(255),
    IN old_team_name VARCHAR(255)
)
BEGIN
   UPDATE team 
   SET team_name = new_team_name 
   WHERE team_name = old_team_name;
END //

DELIMITER ;

CREATE TABLE IF NOT EXISTS `users` (
  `name` varchar(255) NOT NULL,
  `password` VARCHAR(255) NOT NULL,
  PRIMARY KEY (`name`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb3;

-- --------------------------------------------------------
-- 优先创建基础表
--
-- 表的结构 `role`
--

CREATE TABLE IF NOT EXISTS `role` (
  `role_name` varchar(255) NOT NULL COMMENT '角色名',
  `camp` varchar(255) NOT NULL,
  `role_definition1` varchar(255) NOT NULL,
  `role_definition2` varchar(255) DEFAULT NULL,
  PRIMARY KEY (`role_name`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb3;

-- --------------------------------------------------------

--
-- 表的结构 `team`
--

CREATE TABLE IF NOT EXISTS `team` (
  `team_name` varchar(255) NOT NULL,
  `coach` varchar(255) DEFAULT NULL,
  `team_leader` varchar(255) DEFAULT NULL,
  PRIMARY KEY (`team_name`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb3;

-- --------------------------------------------------------
-- 中间层表
--
-- 表的结构 `player`
--

CREATE TABLE IF NOT EXISTS `player` (
  `player_name` varchar(255) NOT NULL,
  `player_id` varchar(255) DEFAULT NULL,
  `common_role1` varchar(255) DEFAULT NULL,
  `common_role2` varchar(255) DEFAULT NULL,
  `team_name` varchar(255) DEFAULT NULL,
  PRIMARY KEY (`player_name`),
  KEY `team_name` (`team_name`),
  KEY `player_ibfk_1` (`common_role1`),
  KEY `player_ibfk_2` (`common_role2`),
  CONSTRAINT `player_ibfk_1` FOREIGN KEY (`common_role1`) REFERENCES `role` (`role_name`) ON DELETE RESTRICT ON UPDATE CASCADE,
  CONSTRAINT `player_ibfk_2` FOREIGN KEY (`common_role2`) REFERENCES `role` (`role_name`) ON DELETE RESTRICT ON UPDATE CASCADE,
  CONSTRAINT `team_name` FOREIGN KEY (`team_name`) REFERENCES `team` (`team_name`) ON DELETE SET NULL ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb3;

-- --------------------------------------------------------
-- 最后创建依赖表
--
-- 表的结构 `abyss_game`
--

CREATE TABLE IF NOT EXISTS `abyss_game` (
  `session` varchar(255) NOT NULL,
  `champion_team` varchar(255) DEFAULT NULL,
  `player_mvp` varchar(255) DEFAULT NULL,
  `password1` varchar(255) DEFAULT NULL,
  PRIMARY KEY (`session`),
  KEY `champion_team` (`champion_team`),
  KEY `player_mvp` (`player_mvp`),
  CONSTRAINT `abyss_game_ibfk_1` FOREIGN KEY (`champion_team`) REFERENCES `team` (`team_name`) ON DELETE SET NULL ON UPDATE CASCADE,
  CONSTRAINT `abyss_game_ibfk_2` FOREIGN KEY (`player_mvp`) REFERENCES `player` (`player_name`) ON DELETE SET NULL ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb3;



INSERT INTO `users` (`name`, `password`) VALUES 
('root', '123456')；
-- 转存表中的数据 `abyss_game`
--

INSERT INTO `abyss_game` (`session`, `champion_team`, `player_mvp`, `password1`) VALUES
('2025LPL第一赛段', 'TES', '喻文波', '2025sea1');
-- 转存表中的数据 `player`
--

INSERT INTO `player` (`player_name`, `player_id`, `common_role1`, `common_role2`, `team_name`) VALUES
('白家浩', '369', '荒漠屠夫', '未来守护者', 'TES'),
('徐进赫', 'Kanavi', '德邦总管', '上古领主', 'TES'),
('林坚', 'Creme', '沙漠皇帝', '符文法师', 'TES'),
('喻文波', 'JackeyLove', '探险家', '惩戒之箭', 'TES'),
('刘青松', 'Crisp', '牛头酋长', '深海泰坦', 'TES'),
('李炫君', 'Flandre', '亡灵战神', '未来守护者', 'AL'),
('李承勇', 'Tarzan', '百裂冥犬', '德邦总管', 'AL'),
('崔校军', 'Shanks', '岩雀', '沙漠皇帝', 'AL'),
('王杰', 'Hope', '惩戒之箭', '虚空之女', 'AL'),
('金珍洪', 'Kael', '曙光女神', '万花通灵', 'AL'),
('胡嘉乐', 'Ale', '亡灵战神', '机械公敌', 'JDG'),
('彭立勋', 'Xun', '百裂冥犬', '皮城执法官', 'JDG'),
('李汭燦', 'Scout', '岩雀', '封魔剑魂', 'JDG'),
('金修奂', 'Peyz', '赏金猎人', '复仇之矛', 'JDG'),
('娄运峰', 'MISSING', '牛头酋长', '深海泰坦', 'JDG'),
('陈泽彬', 'Bin', '牧魂人', '机械公敌', 'BLG'),
('杨陵', 'Beichuan', '德邦总管', '北地之怒', 'BLG'),
('卓定', 'Knight', '岩雀', '封魔剑魂', 'BLG'),
('赵嘉豪', 'Elk', '探险家', '戏命师', 'BLG'),
('骆文俊', 'ON', '牛头酋长', '万花通灵', 'BLG'),
('姜承錄', 'TheShy', '牧魂人', '亡灵战神', 'IG'),
('赵礼杰', 'Jiejie', '上古领主', '百裂冥犬', 'IG'),
('宋义进', 'Rookie', '符文法师', '离群之刺', 'IG'),
('陈伟', 'GALA', '探险家', '惩戒之箭', 'IG'),
('田野', 'Meiko', '万花通灵', '牛头酋长', 'IG'),
('戴逸', 'Cube', '机械公敌', '亡灵战神', 'WE'),
('王梦齐', 'Monki', '上古领主', '圣锤之毅', 'WE'),
('金洪調', 'Karis', '离群之刺', '岩雀', 'WE'),
('金泰潤', 'Taeyoon', '探险家', '惩戒之箭', 'WE'),
('赵哲灿', 'Vampire', '炼金男爵', '曙光女神', 'WE'),
('陈晨', 'Breathe', '铁血狼母', '亡灵战神', 'WBG'),
('高天亮', 'Tian', '不屈之枪', '上古领主', 'WBG'),
('李元浩', 'Xiaohu', '岩雀', '符文法师', 'WBG'),
('王光宇', 'Light', '虚空之女', '赏金猎人', 'WBG'),
('施旭烨', 'Erha', '镕铁少女', '炼金男爵', 'WBG'),
('徐文杰', 'sheer', '荒漠屠夫', '机械公敌', 'FPX'),
('赵志强', 'shad0w', '皮城执法官', '百裂冥犬', 'FPX'),
('阳杰', 'Care', '符文法师', '岩雀', 'FPX'),
('邹维', 'Assum', '赏金猎人', '英勇投弹手', 'FPX'),
('孙俊委', 'Jwei', '幻翎', '镕铁少女', 'FPX'),
('麥富強', 'Solokill', '亡灵战神', '牧魂人', 'NIP'),
('毛安', 'Aki', '德邦总管', '盲僧', 'NIP'),
('金泰相', 'Doinb', '解脱者', '奥术先驱', 'NIP'),
('胡洪超', 'Leave', '惩戒之箭', '虚空之女', 'NIP'),
('郭鹏', 'ppgod', '曙光女神', '深海泰坦', 'NIP');

-- 转存表中的数据 `role`
--

INSERT INTO `role` (`role_name`, `camp`, `role_definition1`, `role_definition2`) VALUES
('沙漠皇帝', '法师', '中路', NULL),
('符文法师', '法师', '中路', '上路'),
('荒漠屠夫', '战士', '上路', '中路'),
('探险家', '射手', '下路', NULL),
('惩戒之箭', '射手', '下路', NULL),
('百裂冥犬', '刺客', '打野', NULL),
('牧魂人', '战士', '上路', NULL),
('虚空之女', '射手', '下路', NULL),
('岩雀', '法师', '中路', NULL),
('铁血狼母', '战士', '上路', NULL),
('未来守护者', '战士', '上路', '中路'),
('机械公敌', '法师', '上路', NULL),
('牛头酋长', '坦克', '辅助', NULL),
('深海泰坦', '坦克', '辅助', NULL),
('亡灵战神', '坦克', '上路', NULL),
('封魔剑魂', '战士', '中路','上路'),
('赏金猎人', '射手', '下路',  NULL),
('德邦总管', '战士', '打野', NULL),
('不屈之枪', '战士', '打野', NULL),
('上古领主', '坦克', '打野', NULL),
('曙光女神', '坦克', '辅助', NULL),
('万花通灵', '法师', '辅助', '中路'),
('皮城执法官', '战士', '打野', NULL),
('复仇之矛', '射手', '下路', NULL),
('北地之怒', '坦克', '打野', NULL),
('戏命师', '射手', '下路', NULL),
('离群之刺', '刺客', '中路', '上路'),
('圣锤之毅', '坦克', '打野','上路'),
('炼金男爵', '法师', '辅助', NULL),
('镕铁少女', '坦克', '辅助', NULL),
('英勇投弹手', '射手', '下路', '中路'),
('幻翎', '法师', '辅助', NULL),
('盲僧', '战士', '打野', NULL),
('解脱者', '刺客', '中路', NULL),
('奥术先驱', '法师', '中路',  NULL);
-- 转存表中的数据 `team`
--

INSERT INTO `team` (`team_name`, `coach`, `team_leader`) VALUES
('TES', 'Homme','喻文波'),
('AL', 'Tabe', NULL),
('JDG', 'Sin', NULL),
('BLG', 'Maokai', '陈泽彬'),
('IG', 'Daeny', '田野'),
('WE', 'Teacherma', NULL),
('WBG', 'Despa1r', '李元浩'),
('FPX', 'Chengz', '阳杰'),
('NIP', 'Rashomon', '金泰相');


-- --------------------------------------------------------
-- 触发器修正
--
-- 触发器 `abyss_game`
--
DELIMITER $$
DROP TRIGGER IF EXISTS `abyss_game_insert`$$
CREATE TRIGGER `abyss_game_insert` BEFORE INSERT ON `abyss_game`
FOR EACH ROW
BEGIN
    DECLARE team_exists INT DEFAULT 0;
    DECLARE player_exists INT DEFAULT 0;
    
    -- 仅当champion_team和player_mvp均非空时处理
    IF NEW.champion_team IS NOT NULL AND NEW.player_mvp IS NOT NULL THEN
        -- 检查战队是否存在
        SELECT COUNT(*) INTO team_exists FROM `team` WHERE `team_name` = NEW.`champion_team`;
        -- 检查选手是否存在
        SELECT COUNT(*) INTO player_exists FROM `player` WHERE `player_name` = NEW.`player_mvp` AND `team_name` = NEW.`champion_team`;
        
        -- 逻辑处理
        IF team_exists = 0 THEN
            INSERT INTO `team` (`team_name`) VALUES (NEW.`champion_team`);
        END IF;
        
        IF player_exists = 0 THEN
            INSERT INTO `player` (`player_name`, `team_name`) VALUES (NEW.`player_mvp`, NEW.`champion_team`);
        END IF;
    END IF;
END$$
DELIMITER ;

-- --
-- 触发器 `player`
--
DROP TRIGGER IF EXISTS `check_player_team`;
DELIMITER //
CREATE TRIGGER `check_player_team` BEFORE INSERT ON `player`
 FOR EACH ROW BEGIN
    IF NOT EXISTS (
        SELECT *
        FROM team
        WHERE team_name = NEW.team_name
    ) THEN
        SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT = 'team_name does not exist in team table.';
    END IF;
    IF EXISTS (
        SELECT *
        FROM player
        WHERE player_name = NEW.player_name
    ) THEN
        SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT = 'player_name already exists in player table.';
    END IF;
END
//
DELIMITER ;
DROP TRIGGER IF EXISTS `update_player_in_game`;
DELIMITER //
CREATE TRIGGER `update_player_in_game` AFTER UPDATE ON `player`
 FOR EACH ROW UPDATE abyss_game 
  SET player_mvp = NEW.player_name 
  WHERE player_mvp = OLD.player_name
//
DELIMITER ;
DROP TRIGGER IF EXISTS `delete_player`;
DELIMITER //
CREATE TRIGGER `delete_player` BEFORE DELETE ON `player`
 FOR EACH ROW BEGIN
    DECLARE count INT;
    SELECT COUNT(*) INTO count FROM abyss_game WHERE champion_team = OLD.team_name OR player_mvp = OLD.player_name;
    IF count > 0 THEN
        SIGNAL SQLSTATE '45000' 
        SET MESSAGE_TEXT = 'Cannot delete player as there are related records in abyss_game table';
    END IF;
END
//
DELIMITER ;

--
-- 触发器 `team`
--
DROP TRIGGER IF EXISTS `update_team_name_in_game`;
DELIMITER //
CREATE TRIGGER `update_team_name_in_game` AFTER UPDATE ON `team`
 FOR EACH ROW UPDATE abyss_game 
  SET champion_team = NEW.team_name 
  WHERE champion_team = OLD.team_name
//
DELIMITER ;
DROP TRIGGER IF EXISTS `update_team_name_in_player`;
DELIMITER //
CREATE TRIGGER `update_team_name_in_player` AFTER UPDATE ON `team`
 FOR EACH ROW UPDATE player 
  SET team_name = NEW.team_name
  WHERE team_name = OLD.team_name
//
DELIMITER ;
DROP TRIGGER IF EXISTS `del_player_on_delete_team`;
DELIMITER //
CREATE TRIGGER `del_player_on_delete_team` BEFORE DELETE ON `team`
 FOR EACH ROW BEGIN
  DECLARE team_count INT;
  SET team_count = (SELECT COUNT(*) FROM abyss_game WHERE champion_team = OLD.team_name);
  IF team_count = 0 THEN
    DELETE FROM player WHERE team_name = OLD.team_name;
  ELSE
    SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT = 'team_name already exists in abyss_game table.';
  END IF;
END
//
DELIMITER ;

-- --------------------------------------------------------
-- 视图修正（使用延迟创建）
--
-- 视图结构 `player_common_role_definition`
--
CREATE OR REPLACE VIEW `player_common_role_definition` AS
SELECT 
  p.team_name,
  p.player_name,
  p.common_role1,
  r1.role_definition1 AS role_def1_1,
  r1.role_definition2 AS role_def2_1,
  p.common_role2,
  r2.role_definition1 AS role_def1_2,
  r2.role_definition2 AS role_def2_2
FROM player p
LEFT JOIN role r1 ON p.common_role1 = r1.role_name
LEFT JOIN role r2 ON p.common_role2 = r2.role_name;


-- --------------------------------------------------------

SET FOREIGN_KEY_CHECKS=1;  -- 重新启用外键约束检查

/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;