CREATE DEFINER = CURRENT_USER TRIGGER `pankki`.`tilit_AFTER_UPDATE` AFTER UPDATE ON `tilit` FOR EACH ROW
BEGIN
  IF NEW.Luottoraja IS NOT NULL AND NEW.Saldo > OLD.Saldo THEN
    INSERT INTO `pankki`.`tilitapahtumat` 
      (Tilinumero, idKortti, Aika, Tapahtuma, Summa)
    SELECT 
      NEW.Tilinumero,
      kt.idKortti,
      NOW(),
      'Nosto (Credit)',
      (NEW.Saldo - OLD.Saldo)
    FROM `pankki`.`kortti_tilit` kt
    WHERE kt.Tilinumero = NEW.Tilinumero
    LIMIT 1;

  ELSEIF NEW.Saldo < OLD.Saldo THEN
    INSERT INTO `pankki`.`tilitapahtumat` 
      (Tilinumero, idKortti, Aika, Tapahtuma, Summa)
    SELECT 
      NEW.Tilinumero,
      kt.idKortti,
      NOW(),
      'Nosto (Debit)',
      (OLD.Saldo - NEW.Saldo)
    FROM `pankki`.`kortti_tilit` kt
    WHERE kt.Tilinumero = NEW.Tilinumero
    LIMIT 1;
  END IF;
END