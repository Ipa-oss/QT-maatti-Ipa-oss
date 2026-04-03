CREATE DEFINER = CURRENT_USER TRIGGER `pankki`.`tilit_BEFORE_UPDATE` BEFORE UPDATE ON `tilit` FOR EACH ROW
BEGIN
DECLARE error_message VARCHAR(500);
  IF NEW.Luottoraja IS NOT NULL THEN
    IF NEW.Saldo > OLD.Saldo THEN
      IF NEW.Saldo > NEW.Luottoraja THEN
        SET error_message = CONCAT('Nosto hylätty: Luottoraja ylittyy. Nykyinen saldo: ', CAST(OLD.Saldo AS CHAR), ', Haluttu nosto: ', CAST((NEW.Saldo - OLD.Saldo) AS CHAR), ', Luottoraja: ', CAST(NEW.Luottoraja AS CHAR));
        SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT = error_message;
      END IF;
    END IF;
  ELSE
    IF NEW.Saldo < OLD.Saldo THEN
      IF NEW.Saldo < 0 THEN
        SET error_message = CONCAT('Nosto hylätty: Ei riittävästi saldoa. Nykyinen saldo: ', CAST(OLD.Saldo AS CHAR), ', Haluttu nosto: ', CAST((OLD.Saldo - NEW.Saldo) AS CHAR));
        SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT = error_message;
      END IF;
    END IF;
  END IF;
END