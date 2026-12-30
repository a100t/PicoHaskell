module Main where

-- Render a small multi-line report. Both the selected template and the
-- changing suffix are data dependent.
render :: Int -> String -> String
render mode rest
  | mode < 2 = concat ["status: pending\n", "action: wait\n", "retry: yes\n",
                       "details: not available\n", "request: "] ++ rest
  | otherwise = concat ["status: complete\n", "action: archive\n", "retry: no\n",
                        "details: no errors\n", "request: "] ++ rest

report :: Int -> Int -> Int
report 0 acc = acc
report n acc = let text = render (n `rem` 7) (show n)
                   next = acc + length text + fromEnum (last text)
               in next `seq` report (n-1) next

main = do
  c <- getChar
  print (report (fromEnum c*120) 0)
