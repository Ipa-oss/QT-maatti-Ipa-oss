CREATE DEFINER = CURRENT_USER TRIGGER `pankki`.`tilit_AFTER_UPDATE` AFTER UPDATE ON `tilit` FOR EACH ROW
BEGIN
  DECLARE idKortti VARCHAR(255);
  
  IF @kortti_id IS NOT NULL THEN
    SET idKortti = @kortti_id;
  ELSE
    SELECT idKortti INTO idKortti 
    FROM `pankki`.`kortti_tilit` 
    WHERE Tilinumero = NEW.Tilinumero 
    LIMIT 1;
  END IF;
  
  IF NEW.Luottoraja IS NOT NULL THEN
    IF NEW.Saldo > OLD.Saldo THEN
      INSERT INTO `pankki`.`tilitapahtumat` 
        (Tilinumero, idKortti, Aika, Tapahtuma, Summa)
      VALUES
        (NEW.Tilinumero, idKortti, NOW(), 'Nosto (Credit)', (NEW.Saldo - OLD.Saldo));
    ELSEIF NEW.Saldo < OLD.saldo THEN
      INSERT INTO `pankki`.`tilitapahtumat` 
        (Tilinumero, idKortti, Aika, Tapahtuma, Summa)
      VALUES
        (NEW.Tilinumero, idKortti, NOW(), 'Talletus (Credit)', (OLD.Saldo - NEW.Saldo));
    END IF;


  ELSEIF NEW.Luottoraja IS NULL THEN
    IF NEW.Saldo < OLD.Saldo THEN
      INSERT INTO `pankki`.`tilitapahtumat` 
        (Tilinumero, idKortti, Aika, Tapahtuma, Summa)
      VALUES
        (NEW.Tilinumero, idKortti, NOW(), 'Nosto (Debit)', (OLD.Saldo - NEW.Saldo));
    ELSEIF NEW.Saldo > OLD.saldo THEN
      INSERT INTO `pankki`.`tilitapahtumat` 
        (Tilinumero, idKortti, Aika, Tapahtuma, Summa)
      VALUES
        (NEW.Tilinumero, idKortti, NOW(), 'Talletus (Debit)', (NEW.Saldo - OLD.Saldo));
    END IF;
  END IF;
  
  SET @kortti_id = NULL;
END