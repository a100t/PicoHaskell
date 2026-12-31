module ArgumentUnwind where

import Control.Exception
import System.Directory (doesFileExist)
import System.Environment (getArgs, getExecutablePath)
import System.Process

data Fault = Fault Int deriving Show
instance Exception Fault

recover :: Fault -> IO Int
recover (Fault n) = return n

-- Each failure happens after some native strings have already been built.
-- An argument or environment failure must occur before creating a child.
attempt :: FilePath -> Int -> IO Int
attempt exe n = do
  let args = "child" : replicate 12 "two words"
      broken = replicate (100+n) 'x' ++ throw (Fault n)
      vars = [("ITEM" ++ show i,show i) | i <- [1..10::Int]]
      run = case n `rem` 4 of
        0 -> rawSystem exe (args ++ [broken]) >> return 0
        1 -> rawSystem exe (args ++ throw (Fault n)) >> return 0
        2 -> createProcess (proc exe args) {env = Just (vars ++ [("LAST",broken)])} >> return 0
        _ -> doesFileExist broken >> return 0
  catch run recover

main = do
  args <- getArgs
  case args of
    [] -> do
      exe <- getExecutablePath
      results <- mapM (attempt exe) [1..40]
      print (sum results)
    _ -> putStrLn "unexpected child"
