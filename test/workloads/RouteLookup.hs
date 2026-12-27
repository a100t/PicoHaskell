module Main where

-- Resolve a stream of requests against a shared routing table. Local
-- overrides precede the defaults, and some requests miss both tables.
serve :: [(String,Int)] -> [String] -> [String] -> Int -> Int
serve _ _ [] total = total
serve routes blocked (name:rest) total =
  let amount = if name `elem` blocked then 0 else
                 case lookup name routes of
                   Just cost -> cost
                   Nothing -> -1
      next = total + amount
  in next `seq` serve routes blocked rest next

main = do
  c <- getChar
  let labels = words "load save status sync upload fetch reset login logout commit push pull search scan refresh"
      routes = ("sync",23) : zip labels [1..]
      blocked = words "delete remove reset"
      requests = words ("sync fetch " ++ [c] ++ "oad reset refresh missing search status logout")
  print (serve routes blocked (take (fromEnum c * 400) (cycle requests)) 0)
